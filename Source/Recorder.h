#pragma once
#include <juce_audio_formats/juce_audio_formats.h>
#include <atomic>

class Recorder
{
public:
    ~Recorder() { stop(); }

    bool start (const juce::File& file, double sampleRate, int bitDepth)
    {
        stop();
        file.deleteFile();
        auto stream = std::unique_ptr<juce::FileOutputStream> (file.createOutputStream());
        if (stream == nullptr) return false;

        juce::WavAudioFormat wav;
        std::unique_ptr<juce::OutputStream> os (stream.release());
        auto options = juce::AudioFormatWriter::Options{}
                           .withSampleRate (sampleRate)
                           .withNumChannels (2)
                           .withBitsPerSample (bitDepth);
        auto writer = wav.createWriterFor (os, options);
        if (writer == nullptr) return false;

        threadedWriter.reset (new juce::AudioFormatWriter::ThreadedWriter (writer.release(), thread, 32768));
        thread.startThread();
        recording = true;
        return true;
    }

    void stop()
    {
        recording = false;
        threadedWriter.reset();
        thread.stopThread (1000);
    }

    bool isRecording() const { return recording; }

    void write (const juce::AudioBuffer<float>& buffer)
    {
        if (! recording || threadedWriter == nullptr) return;
        const float* ch[2] = { buffer.getReadPointer (0),
                               buffer.getReadPointer (buffer.getNumChannels() > 1 ? 1 : 0) };
        threadedWriter->write (ch, buffer.getNumSamples());
    }

private:
    juce::TimeSliceThread thread { "recorder" };
    std::unique_ptr<juce::AudioFormatWriter::ThreadedWriter> threadedWriter;
    std::atomic<bool> recording { false };
};
