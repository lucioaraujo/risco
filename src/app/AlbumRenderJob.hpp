// SPDX-License-Identifier: AGPL-3.0-or-later
// Copyright (C) 2026 Lúcio de Araújo
#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include "BackgroundJob.hpp"
#include "core/AlbumManifest.hpp"
#include "AlbumRenderQueue.hpp"

#include <algorithm>
#include <functional>
#include <string>
#include <utility>

class AlbumRenderJob final : public BackgroundJob {
public:
    AlbumRenderJob(risco::AlbumManifest initial, juce::File folder, int uiLanguage)
        : BackgroundJob("Risco album WAVs"),
          manifest(std::move(initial)), directory(std::move(folder)),
          language(std::clamp(uiLanguage, 0, 3)) {}
    ~AlbumRenderJob() override { stopWork(); }

    void run() override {
        const auto result = risco::app::runAlbumRenderQueue(manifest, directory,
            [this] { return threadShouldExit(); },
            [this](double fraction) { setProgress(fraction); },
            [this](const std::string& message) {
                setStatusMessage(juce::String::fromUTF8(message.c_str()));
            }, language);
        if (result.cancelled)
            finish(State::cancelled, text(language, "WAVs concluídos preservados.", "Completed WAVs preserved.",
                                         "Les WAV terminés ont été conservés.", "Se conservaron los WAV terminados."));
        else
            finish(result.success ? State::ready : State::failed, juce::String::fromUTF8(result.message.c_str()));
    }

private:
    static juce::String text(int language, const char* pt, const char* en,
                             const char* fr, const char* es) {
        const char* values[] = {pt, en, fr, es};
        return juce::String::fromUTF8(values[std::clamp(language, 0, 3)]);
    }

    risco::AlbumManifest manifest;
    juce::File directory;
    int language = 0;
};
