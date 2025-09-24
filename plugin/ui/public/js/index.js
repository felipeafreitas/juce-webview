// Fails due to a missing dependency: plugin/ui/public/js/juce/check_native_interop.js
import * as Juce from "./juce/index.js";

function appendTextToBody(text) {
  const span = document.createElement("span")
  span.textContent = text
  document.body.appendChild(span)
}

const data = window.__JUCE__.initialisationData;

const nativeFunction = Juce.getNativeFunction("nativeFunction");

document.getElementById("vendor").innerHTML = data.vendor;
document.getElementById("pluginName").innerHTML = data.pluginName;
// TODO: Fix this one
// document.getElementById("pluginVersion").innerHTML = data.pluginVersion;

document.addEventListener("DOMContentLoaded", () => {
  const button = document.getElementById("nativeFunctionButton");
  button.addEventListener("click", () => {
    nativeFunction("one", 2, null).then((result) => {
      appendTextToBody(result);
    })
  })

  const emitEventButton = document.getElementById("emitEventButton");
  let emittedCount = 0;
  emitEventButton.addEventListener("click", () => {
    emittedCount++;
    window.__JUCE__.backend.emitEvent("exampleJavascriptEvent", {
      emittedCount
    })
  })
})

window.__JUCE__.backend.addEventListener(
  "exampleEvent",
  (objectFromCppBackend) => {
    appendTextToBody(objectFromCppBackend)
  }
)

