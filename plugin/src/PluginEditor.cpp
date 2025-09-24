#include "JuceWebViewPlugin/PluginEditor.h"
#include "JuceWebViewPlugin/PluginProcessor.h"

namespace webview_plugin {
namespace {
static auto streamToVector(juce::InputStream &stream) {
  using namespace juce;

  std::vector<std::byte> result((size_t)stream.getTotalLength());
  stream.setPosition(0);
  [[maybe_unused]] const auto bytesRead =
      stream.read(result.data(), result.size());
  jassert(bytesRead == (ssize_t)result.size());
  return result;
}

const char *getMimeForExtension(const juce::String &extension) {
  using namespace juce;
  static const std::unordered_map<String, const char *> mimeMap = {
      {{"htm"}, "text/html"},
      {{"html"}, "text/html"},
      {{"txt"}, "text/plain"},
      {{"jpg"}, "image/jpeg"},
      {{"jpeg"}, "image/jpeg"},
      {{"svg"}, "image/svg+xml"},
      {{"ico"}, "image/vnd.microsoft.icon"},
      {{"json"}, "application/json"},
      {{"png"}, "image/png"},
      {{"css"}, "text/css"},
      {{"map"}, "application/json"},
      {{"js"}, "text/javascript"},
      {{"woff2"}, "font/woff2"}};

  if (const auto it = mimeMap.find(extension.toLowerCase());
      it != mimeMap.end())
    return it->second;

  jassertfalse;
  return "";
}
} // namespace

AudioPluginAudioProcessorEditor::AudioPluginAudioProcessorEditor(
    AudioPluginAudioProcessor &p)
    : AudioProcessorEditor(&p), processorRef(p),
      webView{
          juce::WebBrowserComponent::Options{}
              .withResourceProvider(
                  [this](const auto &url) { return getResource(url); })
              .withNativeIntegrationEnabled()
              // Passing the declared consts to the frontend
              .withInitialisationData("vendor", JUCE_COMPANY_NAME)
              .withInitialisationData("pluginName", JUCE_PRODUCT_NAME)
              .withInitialisationData("pluginVersion", JUCE_PRODUCT_VERSION)
              .withNativeFunction(
                  juce::Identifier{"nativeFunction"},
                  [this](const juce::Array<juce::var> &args,
                         juce::WebBrowserComponent::NativeFunctionCompletion
                             completion) {
                    nativeFunction(args, std::move(completion));
                  })
              .withEventListener(
                  "exampleJavascriptEvent",
                  [this](juce::var objectFromFrontend) {
                    labelUpdatedFromJavascript.setText(
                        "Example Javascript event occured with value: " +
                            objectFromFrontend.getProperty("emittedCount", 0)
                                .toString(),
                        juce::dontSendNotification);
                  })} {

  addAndMakeVisible(webView);

  // webView.goToURL("https://juce.com");
  webView.goToURL(webView.getResourceProviderRoot());

  // This is a Lambda (?)
  // Creates a Button that when clicked, run some javascript code
  runJavascriptButton.onClick = [this] {
    constexpr auto JAVASCRIPT_TO_RUN("window.alert('test')");
    webView.evaluateJavascript(
        JAVASCRIPT_TO_RUN,
        [](juce::WebBrowserComponent::EvaluationResult result) {
          if (const auto *resultPtr = result.getResult()) {
            std::cout << "Javascript evaluation result: "
                      << resultPtr->toString() << std::endl;
          } else {
            std::cout << "Javascript evaluation failed because "
                      << result.getError()->message << std::endl;
          }
        });
  };

  addAndMakeVisible(runJavascriptButton);

  emitJavascriptEventButton.onClick = [this] {
    static const juce::Identifier EVENT_ID{"exampleEvent"};
    webView.emitEventIfBrowserIsVisible(EVENT_ID, 42.0);
  };

  addAndMakeVisible(emitJavascriptEventButton);

  addAndMakeVisible(labelUpdatedFromJavascript);

  juce::ignoreUnused(processorRef);

  setResizable(true, true);
  setSize(800, 600);
}

AudioPluginAudioProcessorEditor::~AudioPluginAudioProcessorEditor() {}

void AudioPluginAudioProcessorEditor::resized() {
  auto bounds = getLocalBounds();
  webView.setBounds(bounds.removeFromRight(getWidth() / 2));
  runJavascriptButton.setBounds(bounds.removeFromTop(50).reduced(5));
  emitJavascriptEventButton.setBounds(bounds.removeFromTop(50).reduced(5));
  labelUpdatedFromJavascript.setBounds(bounds.removeFromTop(50).reduced(5));
}

auto AudioPluginAudioProcessorEditor::getResource(const juce::String &url)
    -> std::optional<Resource> {
  static const auto resourceFileRoot = juce::File(
      R"(/Users/freitasfa/Documents/projects/juce-webview/plugin/ui/public)");

  const auto resourceToRetrieve =
      url == "/" ? "index.html" : url.fromFirstOccurrenceOf("/", false, false);

  const auto resource =
      resourceFileRoot.getChildFile(resourceToRetrieve).createInputStream();

  if (resource) {
    const auto extension =
        resourceToRetrieve.fromLastOccurrenceOf(".", false, false);
    return Resource{streamToVector(*resource), getMimeForExtension(extension)};
  }

  return std::nullopt;
}

void AudioPluginAudioProcessorEditor::nativeFunction(
    const juce::Array<juce::var> &args,
    juce::WebBrowserComponent::NativeFunctionCompletion completion) {
  juce::String concatenatedArgs;

  for (const auto &arg : args) {
    concatenatedArgs += arg.toString();
  }

  labelUpdatedFromJavascript.setText("Native function called with args: " +
                                         concatenatedArgs,
                                     juce::dontSendNotification);

  completion("nativeFunction callback: All ok!");
}

} // namespace webview_plugin
