// SPDX-License-Identifier: AGPL-3.0-or-later
// Copyright (C) 2026 Lúcio de Araújo
#pragma once

#include <juce_core/juce_core.h>

#include <functional>
#include <utility>

class BackgroundJob : public juce::Thread {
public:
    enum class State { idle, running, ready, failed, cancelled };
    struct Progress {
        State state = State::idle;
        double fraction = 0.0;
        juce::String detail;
    };

    explicit BackgroundJob(const juce::String& name) : Thread(name) {}

    void begin(const juce::String& preparing, const juce::String& startError) {
        setStatusMessage(preparing);
        if (!startThread(Priority::low)) finish(State::failed, startError);
    }

    Progress snapshot() const {
        const juce::ScopedLock lock(mutex);
        return progress;
    }

    void setProgress(double fraction) {
        const juce::ScopedLock lock(mutex);
        // A checkpoint can still fail after the final calculation.
        progress.fraction = juce::jlimit(0.0, 0.99, fraction);
    }

    void setStatusMessage(const juce::String& detail) {
        const juce::ScopedLock lock(mutex);
        progress.detail = detail;
    }

    void finish(State state, const juce::String& detail) {
        const juce::ScopedLock lock(mutex);
        progress.state = state;
        if (state == State::ready) progress.fraction = 1.0;
        progress.detail = detail;
    }

protected:
    // Called by derived destructors before their work data is released.
    void stopWork() { stopThread(-1); }

private:
    mutable juce::CriticalSection mutex;
    Progress progress{State::running, 0.0, {}};
};

class FunctionBackgroundJob final : public BackgroundJob {
public:
    using Work = std::function<void(BackgroundJob&)>;
    FunctionBackgroundJob(const juce::String& name, Work work)
        : BackgroundJob(name), work(std::move(work)) {}
    ~FunctionBackgroundJob() override { stopWork(); }

    void run() override { work(*this); }

private:
    Work work;
};
