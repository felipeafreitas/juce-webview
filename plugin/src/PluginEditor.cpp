#include "JuceWebViewPlugin/PluginEditor.h"
#include "JuceWebViewPlugin/PluginProcessor.h"

namespace webview_plugin {
AudioPluginAudioProcessorEditor::AudioPluginAudioProcessorEditor(
    AudioPluginAudioProcessor &p)
    : AudioProcessorEditor(&p), processorRef(p),
      webView(juce::WebBrowserComponent::Options{}) {

  addAndMakeVisible(webView);

  webView.goToURL("https://juce.com");

  juce::ignoreUnused(processorRef);

  setResizable(true, true);
  setSize(800, 600);
}

AudioPluginAudioProcessorEditor::~AudioPluginAudioProcessorEditor() {}

void AudioPluginAudioProcessorEditor::resized() {
  webView.setBounds(getLocalBounds());
}
} // namespace webview_plugin