// Stem Separator: drop a song in, get stems back, drag them onto Cubase tracks.
// Audio passes through untouched. The separation runs in a separate Python process.
#include <juce_audio_utils/juce_audio_utils.h>

static juce::File engineHome()
{
    return juce::File::getSpecialLocation (juce::File::userHomeDirectory)
        .getChildFile ("Library/Application Support/StemSeparator");
}

static juce::File outputFolder()
{
    return juce::File::getSpecialLocation (juce::File::userDesktopDirectory).getChildFile ("Separated tracks");
}

// Runs engine/separate.py. Lives in the processor, so it keeps going when the window is closed.
class Job : private juce::Thread, public juce::ChangeBroadcaster
{
public:
    Job() : juce::Thread ("stem separation") {}
    ~Job() override { cancel(); }

    bool running() const { return isThreadRunning(); }

    void start (const juce::StringArray& inputs)
    {
        if (running() || inputs.isEmpty())
            return;

        juce::StringArray cmd { engineHome().getChildFile ("venv/bin/python").getFullPathName(), "-I",
                                engineHome().getChildFile ("engine/separate.py").getFullPathName(),
                                "--out", outputFolder().getFullPathName() };
        cmd.addArray (inputs);
        {
            const juce::ScopedLock sl (lock);
            command = cmd;
            stemList.clear();
            statusText = "starting";
            errorText.clear();
        }
        startThread();
        sendChangeMessage();
    }

    void cancel()
    {
        if (! running())
            return;
        signalThreadShouldExit();
        process.kill();
        stopThread (5000);
        setStatus ("cancelled");
    }

    juce::String status() const { const juce::ScopedLock sl (lock); return statusText; }
    juce::String error() const  { const juce::ScopedLock sl (lock); return errorText; }
    juce::StringArray stems() const { const juce::ScopedLock sl (lock); return stemList; }

private:
    void run() override
    {
        juce::StringArray cmd;
        { const juce::ScopedLock sl (lock); cmd = command; }

        if (! process.start (cmd, juce::ChildProcess::wantStdOut | juce::ChildProcess::wantStdErr))
        {
            setStatus ("could not start the engine - run setup.sh");
            return;
        }

        juce::MemoryOutputStream pending;
        bool finished = false;
        char buffer[512];

        while (! threadShouldExit())
        {
            const int n = process.readProcessOutput (buffer, sizeof (buffer));
            if (n <= 0)
                break;

            for (int i = 0; i < n; ++i)
            {
                if (buffer[i] != '\n' && buffer[i] != '\r')
                {
                    pending.writeByte (buffer[i]);
                    continue;
                }
                finished = handle (pending.toUTF8()) || finished;
                pending.reset();
            }
        }

        if (! finished && ! threadShouldExit())
            setStatus ("the engine stopped unexpectedly");
    }

    bool handle (const juce::String& line)
    {
        const auto rest = line.fromFirstOccurrenceOf (" ", false, false);
        if (line.startsWith ("@STATUS "))
            setStatus (rest);
        else if (line.startsWith ("@STEM "))
        {
            { const juce::ScopedLock sl (lock); stemList.add (rest); }
            sendChangeMessage();
        }
        else if (line.startsWith ("@ERROR "))
        {
            { const juce::ScopedLock sl (lock); errorText = rest; }
            sendChangeMessage();
        }
        else if (line.startsWith ("@DONE "))
        {
            setStatus ("done: " + rest + " songs");
            return true;
        }
        return false;
    }

    void setStatus (const juce::String& s)
    {
        { const juce::ScopedLock sl (lock); statusText = s; }
        sendChangeMessage();
    }

    juce::ChildProcess process;
    juce::CriticalSection lock;
    juce::StringArray command, stemList;
    juce::String statusText { "drop a song or an album folder here" }, errorText;
};

class Processor : public juce::AudioProcessor
{
public:
    Processor()
        : AudioProcessor (BusesProperties()
              .withInput ("Input", juce::AudioChannelSet::stereo(), true)
              .withOutput ("Output", juce::AudioChannelSet::stereo(), true)) {}

    const juce::String getName() const override { return "Stem Separator"; }
    void prepareToPlay (double, int) override {}
    void releaseResources() override {}
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override {}
    bool isBusesLayoutSupported (const BusesLayout& l) const override
    {
        return l.getMainInputChannelSet() == l.getMainOutputChannelSet() && ! l.getMainInputChannelSet().isDisabled();
    }
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}
    void getStateInformation (juce::MemoryBlock&) override {}
    void setStateInformation (const void*, int) override {}

    Job job;
};

class Editor : public juce::AudioProcessorEditor,
               public juce::FileDragAndDropTarget,
               public juce::DragAndDropContainer,
               private juce::ListBoxModel,
               private juce::ChangeListener
{
public:
    explicit Editor (Processor& p) : AudioProcessorEditor (p), job (p.job)
    {
        for (auto* c : std::initializer_list<juce::Component*> { &choose, &cancel, &reveal, &list, &info })
            addAndMakeVisible (c);

        choose.onClick = [this] { chooseFiles(); };
        cancel.onClick = [this] { job.cancel(); };
        reveal.onClick = [] { outputFolder().createDirectory(); outputFolder().revealToUser(); };
        list.setModel (this);
        list.setRowHeight (26);
        info.setJustificationType (juce::Justification::centred);
        job.addChangeListener (this);
        setSize (560, 440);
        refresh();
    }

    ~Editor() override { job.removeChangeListener (this); }

    void paint (juce::Graphics& g) override { g.fillAll (juce::Colour (0xff1d1f24)); }

    void resized() override
    {
        auto r = getLocalBounds().reduced (12);
        auto top = r.removeFromTop (30);
        choose.setBounds (top.removeFromLeft (170));
        top.removeFromLeft (8);
        cancel.setBounds (top.removeFromLeft (90));
        reveal.setBounds (top.removeFromRight (150));
        info.setBounds (r.removeFromTop (60));
        list.setBounds (r);
    }

    bool isInterestedInFileDrag (const juce::StringArray&) override { return ! job.running(); }
    void filesDropped (const juce::StringArray& files, int, int) override { job.start (files); }

private:
    int getNumRows() override { return stems.size(); }

    void paintListBoxItem (int row, juce::Graphics& g, int w, int h, bool selected) override
    {
        if (selected)
            g.fillAll (juce::Colour (0xff3b4252));
        g.setColour (juce::Colours::white);
        g.drawText (juce::File (stems[row]).getFileName(), 8, 0, w - 16, h, juce::Justification::centredLeft);
    }

    // drag a stem from the list straight onto a Cubase track
    juce::var getDragSourceDescription (const juce::SparseSet<int>& rows) override
    {
        juce::StringArray files;
        for (int i = 0; i < rows.size(); ++i)
            files.add (stems[rows[i]]);
        if (! files.isEmpty())
            performExternalDragDropOfFiles (files, false, &list);
        return {};
    }

    void chooseFiles()
    {
        chooser = std::make_unique<juce::FileChooser> ("Choose songs or an album folder", juce::File(),
                                                       "*.wav;*.aif;*.aiff;*.flac;*.mp3;*.m4a");
        chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles
                                  | juce::FileBrowserComponent::canSelectDirectories
                                  | juce::FileBrowserComponent::canSelectMultipleItems,
                              [this] (const juce::FileChooser& fc)
                              {
                                  juce::StringArray files;
                                  for (auto& f : fc.getResults())
                                      files.add (f.getFullPathName());
                                  job.start (files);
                              });
    }

    void changeListenerCallback (juce::ChangeBroadcaster*) override { refresh(); }

    void refresh()
    {
        stems = job.stems();
        auto text = job.status();
        if (job.error().isNotEmpty())
            text << "\nerror: " << job.error();
        info.setText (text, juce::dontSendNotification);
        choose.setEnabled (! job.running());
        cancel.setEnabled (job.running());
        list.updateContent();
        list.repaint();
    }

    Job& job;
    juce::TextButton choose { "Choose songs..." }, cancel { "Cancel" }, reveal { "Show folder" };
    juce::ListBox list;
    juce::Label info;
    juce::StringArray stems;
    std::unique_ptr<juce::FileChooser> chooser;
};

juce::AudioProcessorEditor* Processor::createEditor() { return new Editor (*this); }

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new Processor(); }
