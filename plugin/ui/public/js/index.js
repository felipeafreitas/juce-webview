// Fails due to a missing dependency: plugin/ui/public/js/juce/index.js
// Still work because the native WebView (from your JUCE C++ backend) injects window.__JUCE__
// import * as Juce from "./juce/index.js";

function appendTextToBody(text) {
  const span = document.createElement("span")
  span.textContent = text
  document.body.appendChild(span)
}

const data = window.__JUCE__.initialisationData;

document.addEventListener("DOMContentLoaded", () => {
  document.getElementById("vendor").innerHTML = data.vendor;
  document.getElementById("pluginName").innerHTML = data.pluginName;
  document.getElementById("pluginVersion").innerHTML = data.pluginVersion;
})

window.__JUCE__.backend.addEventListener(
  "exampleEvent",
  (objectFromCppBackend) => {
    appendTextToBody(objectFromCppBackend)
  }
)
