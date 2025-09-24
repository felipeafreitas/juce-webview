#pragma once

#include "JuceWebViewPlugin/PluginProcessor.h"
#include <juce_gui_extra/juce_gui_extra.h>

namespace webview_plugin {
class AudioPluginAudioProcessorEditor final
    : public juce::AudioProcessorEditor {
public:
  explicit AudioPluginAudioProcessorEditor(AudioPluginAudioProcessor &);
  ~AudioPluginAudioProcessorEditor() override;

  void resized() override;

private:
  using Resource = juce::WebBrowserComponent::Resource;
  std::optional<Resource> getResource(const juce::String &url);

  void nativeFunction(
      const juce::Array<juce::var> &args,
      juce::WebBrowserComponent::NativeFunctionCompletion completion);

  // This reference is provided as a quick way for your editor to
  // access the processor object that created it.
  AudioPluginAudioProcessor &processorRef;

  juce::TextButton runJavascriptButton{"Run some Javascript"};
  juce::TextButton emitJavascriptEventButton{"Emit Javascript Event"};

  juce::Label labelUpdatedFromJavascript{"label",
                                         "To be updated from Javascript"};

  juce::WebBrowserComponent webView;

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AudioPluginAudioProcessorEditor)
};
} // namespace webview_plugin
