// SPDX-License-Identifier: AGPL-3.0-or-later
// Copyright (C) 2026 Lúcio de Araújo
#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#include <array>

class BackgroundTaskPanel final : public juce::Component {
public:
    static constexpr int rowCount = 3;
    static constexpr int height = 186;

    BackgroundTaskPanel() {
        for (auto& row : rows) {
            addAndMakeVisible(row.summary);
            addAndMakeVisible(row.detail);
            addChildComponent(row.action);
            addChildComponent(row.play);
            row.play.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff287d6c));
            row.summary.setFont(juce::FontOptions(14.0f, juce::Font::bold));
            row.detail.setFont(juce::FontOptions(13.0f));
            row.detail.setColour(juce::Label::textColourId, juce::Colour(0xffcadce6));
        }
    }

    void setRow(int index, const juce::String& summary, const juce::String& detail,
                double fraction, juce::Colour colour, const juce::String& action,
                const juce::String& playbackAction) {
        auto& row = rows[static_cast<size_t>(index)];
        row.summary.setText(summary, juce::dontSendNotification);
        row.detail.setText(detail, juce::dontSendNotification);
        row.detail.setTooltip(detail);
        row.action.setButtonText(action);
        row.action.setVisible(action.isNotEmpty());
        row.play.setButtonText(playbackAction);
        row.play.setVisible(playbackAction.isNotEmpty());
        layoutRow(index);
        if (row.fraction != fraction || row.colour != colour) {
            row.fraction = fraction;
            row.colour = colour;
            repaint();
        }
    }

    void setAction(int index, std::function<void()> action) {
        rows[static_cast<size_t>(index)].action.onClick = std::move(action);
    }

    void setPlaybackAction(int index, std::function<void()> action) {
        rows[static_cast<size_t>(index)].play.onClick = std::move(action);
    }

    juce::Component& playbackButton(int index) {
        return rows[static_cast<size_t>(index)].play;
    }

    void resized() override {
        for (int i = 0; i < rowCount; ++i) layoutRow(i);
    }

    void paint(juce::Graphics& g) override {
        const auto frame = getLocalBounds().toFloat().reduced(0.5f);
        g.setColour(juce::Colour(0xff102336));
        g.fillRoundedRectangle(frame, 7.0f);
        g.setColour(juce::Colour(0xff43758b));
        g.drawRoundedRectangle(frame, 7.0f, 1.0f);
        for (int i = 0; i < rowCount; ++i) {
            const auto& row = rows[static_cast<size_t>(i)];
            const auto bar = juce::Rectangle<float>(float(padding), float(padding + i * rowHeight + 44),
                                                     float(getWidth() - 2 * padding), 4.0f);
            g.setColour(juce::Colour(0xff263e51));
            g.fillRoundedRectangle(bar, 2.0f);
            g.setColour(row.colour);
            g.fillRoundedRectangle(bar.withWidth(bar.getWidth() * float(row.fraction)), 2.0f);
        }
    }

private:
    void layoutRow(int index) {
        auto& row = rows[static_cast<size_t>(index)];
        const int y = padding + index * rowHeight;
        int right = getWidth() - padding;
        if (row.action.isVisible()) {
            right -= 92;
            row.action.setBounds(right, y, 92, 23);
            right -= 6;
        }
        if (row.play.isVisible()) {
            right -= 104;
            row.play.setBounds(right, y, 104, 23);
            right -= 6;
        }
        row.summary.setBounds(padding, y, std::max(0, right - padding), 22);
        row.detail.setBounds(padding, y + 22, getWidth() - 2 * padding, 18);
    }

    static constexpr int padding = 10;
    static constexpr int rowHeight = 56;
    struct Row {
        juce::Label summary, detail;
        juce::TextButton action, play;
        double fraction = 0.0;
        juce::Colour colour;
    };
    std::array<Row, rowCount> rows;
};
