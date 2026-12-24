#pragma once

#include <juce_audio_formats/juce_audio_formats.h>
#include <atomic>
#include <memory>

class Recorder
{
public:
    ~Recorder()
    {
        stop();
    }

    bool start(const juce::File& file, double sampleRate, int bitDepth)
    {
        stop();

        file.deleteFile();

        auto stream = std::unique_ptr<juce::FileOutputStream>(
            file.createOutputStream());

        if (stream == nullptr)
            return false;

        juce::WavAudioFormat wav;

        auto* writer = wav.createWriterFor(
            stream.get(),
            sampleRate,
            2,
            bitDepth,
            {},
            0
        );

        if (writer == nullptr)
            return false;

        stream.release();

        thread.startThread();

        threadedWriter.reset(
            new juce::AudioFormatWriter::ThreadedWriter(
                writer,
                thread,
                32768
            )
        );

        recording = true;
        return true;
    }

    void stop()
    {
        recording = false;
        threadedWriter.reset();
        thread.stopThread(1000);
    }

    bool isRecording() const
    {
        return recording;
    }

    void write(const juce::AudioBuffer<float>& buffer)
    {
        if (!recording || threadedWriter == nullptr)
            return;

        if (buffer.getNumChannels() < 1)
            return;

        const float* channels[2] =
        {
            buffer.getReadPointer(0),
            buffer.getReadPointer(
                buffer.getNumChannels() > 1 ? 1 : 0)
        };

        threadedWriter->write(
            channels,
            buffer.getNumSamples()
        );
    }

private:
    juce::TimeSliceThread thread { "recorder" };

    std::unique_ptr<
        juce::AudioFormatWriter::ThreadedWriter
    > threadedWriter;

    std::atomic<bool> recording { false };
};
