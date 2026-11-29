#include "PluginEditor.h"

namespace Tremolo {
    PluginEditor::PluginEditor(PluginProcessor& p) : AudioProcessorEditor(&p) { }

    void PluginEditor::resized() {
        const auto bounds = getLocalBounds();
        background.setBounds(bounds);
        logo.setBounds({16, 16, 105, 24});
    }
}
