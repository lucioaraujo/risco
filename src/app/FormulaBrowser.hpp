// SPDX-License-Identifier: AGPL-3.0-or-later
// Copyright (C) 2026 Lúcio de Araújo
#pragma once

#include "core/FormulaLibrary.hpp"
#include <juce_gui_basics/juce_gui_basics.h>
#include <algorithm>
#include <functional>
#include <initializer_list>
#include <utility>
#include <vector>

class FormulaBrowser final : public juce::Component, private juce::ListBoxModel {
public:
    struct Entry {
        risco::FormulaRecord formula;
        bool fromCatalog = false;
    };

    FormulaBrowser(std::vector<Entry> formulas, int selected, int language)
        : labels(translations[static_cast<size_t>(juce::jlimit(0, 3, language - 1))]),
          entries(std::move(formulas)), list("formulas", this) {
        for (const auto& entry : entries) {
            const auto& f = entry.formula;
            searchable.push_back(text(f.name) + " " + text(f.author) + " " + text(f.expression) +
                " " + text(f.source) + " " + text(f.sourceId) + " " + text(f.license));
        }
        for (auto* child : std::initializer_list<juce::Component*>{
                 &searchLabel, &search, &source, &summary, &list, &details, &listen, &stop, &select, &reuse, &close})
            addAndMakeVisible(child);
        searchLabel.setText(utf(labels.searchLabel), juce::dontSendNotification);
        searchLabel.setColour(juce::Label::textColourId, juce::Colour(0xffe0f6ff));
        search.setInputRestrictions(128);
        search.setTextToShowWhenEmpty(utf(labels.search), juce::Colour(0xff506477));
        search.setTitle(utf(labels.search));
        search.setTooltip(utf(labels.search));
        search.onTextChange = [this] { updateResults(); };
        search.onReturnKey = [this] { if (!results.empty()) list.grabKeyboardFocus(); };
        search.onEscapeKey = [this] { closeBrowser(); };
        source.addItem(utf(labels.all), 1);
        source.addItem(utf(labels.local), 2);
        source.addItem("Dollchan", 3);
        source.setSelectedId(1);
        source.onChange = [this] { updateResults(); };
        list.setColour(juce::ListBox::backgroundColourId, juce::Colour(0xff0e1c2b));
        list.setRowHeight(27);
        summary.setColour(juce::Label::textColourId, juce::Colour(0xffa9becf));
        details.setReadOnly(true);
        details.setMultiLine(true, true);
        details.setColour(juce::TextEditor::backgroundColourId, juce::Colour(0xff101e2d));
        details.setColour(juce::TextEditor::textColourId, juce::Colour(0xffe0f6ff));
        details.setFont(juce::Font(juce::FontOptions("DejaVu Sans Mono", 13.0f, juce::Font::plain)));
        listen.setButtonText(utf(labels.listen));
        stop.setButtonText(utf(labels.stop));
        stop.setEnabled(false);
        select.setButtonText(utf(labels.select));
        reuse.setButtonText(utf(labels.reuse));
        close.setButtonText(utf(labels.close));
        reuse.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff287e73));
        listen.onClick = [this] { listenToSelection(); };
        stop.onClick = [this] { if (onStop) onStop(); };
        select.onClick = [this] {
            if (const auto* entry = selection(); entry != nullptr && onSelect) {
                onSelect(*entry);
                closeBrowser();
            }
        };
        reuse.onClick = [this] {
            if (const auto* entry = selection(); entry != nullptr && onReuse && onReuse(*entry))
                closeBrowser();
        };
        close.onClick = [this] { closeBrowser(); };
        updateResults(selected);
        setAlwaysOnTop(true);
    }

    void focusSearch() { search.grabKeyboardFocus(); }
    void setAuditionActive(bool active) { stop.setEnabled(active); }
    void setFeedback(const juce::String& message) { summary.setText(message, juce::dontSendNotification); }

    std::function<bool(const Entry&)> onReuse;
    std::function<void(const Entry&)> onListen, onSelect;
    std::function<void()> onStop, onClose;

private:
    struct Labels {
        const char *title, *searchLabel, *search, *all, *local, *listen, *stop;
        const char *select, *reuse, *close, *empty, *rightsUnverified;
    };
    static constexpr Labels translations[] = {
        {"Repositório de funções", "Buscar", "Buscar nome, autor ou fórmula", "Todas as origens", "Biblioteca local", "Ouvir 4 s", "Parar",
         "Selecionar", "Reusar na grade", "Fechar", "Nenhuma fórmula encontrada.", "Direitos não verificados"},
        {"Formula library", "Search", "Search by name, author or formula", "All sources", "Local library", "Listen 4 s", "Stop",
         "Select", "Reuse on grid", "Close", "No formulas found.", "Rights unverified"},
        {"Bibliothèque de formules", "Chercher", "Chercher par nom, auteur ou formule", "Toutes les sources", "Bibliothèque locale", "Écouter 4 s", "Arrêter",
         "Choisir", "Réutiliser", "Fermer", "Aucune formule trouvée.", "Droits non vérifiés"},
        {"Biblioteca de fórmulas", "Buscar", "Buscar nombre, autor o fórmula", "Todos los orígenes", "Biblioteca local", "Oír 4 s", "Parar",
         "Seleccionar", "Reusar en la cuadrícula", "Cerrar", "No se encontraron fórmulas.", "Derechos sin verificar"}
    };

    static juce::String utf(const char* value) { return juce::String::fromUTF8(value); }
    static juce::String text(const std::string& value) { return utf(value.c_str()); }

    juce::Rectangle<int> panel() const {
        return getLocalBounds().withSizeKeepingCentre(std::min(800, getWidth() - 36),
                                                       std::min(520, getHeight() - 36));
    }

    void paint(juce::Graphics& g) override {
        g.fillAll(juce::Colour(0xb0070c15));
        const auto box = panel().toFloat();
        g.setColour(juce::Colour(0xff19293b));
        g.fillRoundedRectangle(box, 8.0f);
        g.setColour(juce::Colour(0xff4386a0));
        g.drawRoundedRectangle(box.reduced(0.5f), 8.0f, 1.0f);
        g.setColour(juce::Colour(0xffe0f6ff));
        g.setFont(juce::Font(juce::FontOptions(19.0f, juce::Font::bold)));
        g.drawText(utf(labels.title), panel().reduced(20).removeFromTop(32), juce::Justification::centredLeft);
    }

    void resized() override {
        auto area = panel().reduced(20);
        close.setBounds(area.removeFromTop(32).removeFromRight(86));
        area.removeFromTop(10);
        auto filters = area.removeFromTop(30);
        source.setBounds(filters.removeFromRight(190));
        filters.removeFromRight(8);
        searchLabel.setBounds(filters.removeFromLeft(72));
        search.setBounds(filters);
        summary.setBounds(area.removeFromTop(26));
        auto buttons = area.removeFromBottom(32);
        reuse.setBounds(buttons.removeFromRight(166));
        buttons.removeFromRight(8);
        select.setBounds(buttons.removeFromRight(108));
        listen.setBounds(buttons.removeFromLeft(112));
        buttons.removeFromLeft(8);
        stop.setBounds(buttons.removeFromLeft(86));
        area.removeFromBottom(8);
        details.setBounds(area.removeFromBottom(80));
        area.removeFromBottom(8);
        list.setBounds(area);
    }

    bool keyPressed(const juce::KeyPress& key) override {
        if (key == juce::KeyPress::escapeKey) {
            closeBrowser();
            return true;
        }
        return false;
    }

    void closeBrowser() { if (onClose) onClose(); }
    int getNumRows() override { return int(results.size()); }

    const Entry* resultAt(int row) const {
        return row < 0 || row >= int(results.size()) ? nullptr
            : &entries[static_cast<size_t>(results[static_cast<size_t>(row)])];
    }

    const Entry* selection() const { return resultAt(list.getSelectedRow()); }

    void paintListBoxItem(int row, juce::Graphics& g, int width, int height, bool selected) override {
        const auto* entry = resultAt(row);
        if (!entry) return;
        if (selected || row % 2 != 0)
            g.fillAll(juce::Colour(selected ? 0xff265468 : 0xff17283a));
        auto rowBounds = juce::Rectangle<int>(0, 0, width, height).reduced(10, 0);
        const auto nameBounds = rowBounds.removeFromLeft(rowBounds.getWidth() * 52 / 100);
        g.setColour(juce::Colour(0xffe0f6ff));
        g.setFont(juce::Font(juce::FontOptions(14.0f, juce::Font::bold)));
        g.drawText(text(entry->formula.name), nameBounds, juce::Justification::centredLeft, true);
        g.setColour(juce::Colour(0xffb2cbdc));
        g.setFont(juce::Font(juce::FontOptions(13.0f)));
        g.drawText(text(entry->formula.author) + utf(" · ") +
                       (entry->fromCatalog ? juce::String("Dollchan") : utf(labels.local)),
                   rowBounds, juce::Justification::centredLeft, true);
    }

    void listenToSelection() {
        if (const auto* entry = selection(); entry != nullptr && onListen) onListen(*entry);
    }

    void returnKeyPressed(int row) override { if (resultAt(row)) listenToSelection(); }
    void listBoxItemDoubleClicked(int row, const juce::MouseEvent&) override {
        if (resultAt(row)) listenToSelection();
    }

    void selectedRowsChanged(int) override {
        const auto* entry = selection();
        for (auto* button : {&listen, &select, &reuse}) button->setEnabled(entry != nullptr);
        juce::String description;
        if (entry != nullptr) {
            const auto& formula = entry->formula;
            description = text(formula.name) + utf(" · ") + text(formula.author);
            if (!formula.license.empty())
                description += utf(" · ") + (formula.license == "rights-unverified"
                    ? utf(labels.rightsUnverified) : text(formula.license));
            description += "\n" + text(formula.expression);
            if (!formula.source.empty()) description += "\n" + text(formula.source);
            if (!formula.sourceId.empty()) description += "\n" + text(formula.sourceId);
        }
        details.setText(description, false);
    }

    void updateResults(int preferred = -1) {
        if (preferred < 0 && list.getSelectedRow() >= 0 && list.getSelectedRow() < int(results.size()))
            preferred = results[static_cast<size_t>(list.getSelectedRow())];
        const auto query = search.getText().trim();
        const int filter = source.getSelectedId();
        results.clear();
        int row = -1;
        for (size_t i = 0; i < entries.size(); ++i) {
            if ((filter == 2 && entries[i].fromCatalog) || (filter == 3 && !entries[i].fromCatalog) ||
                !searchable[i].containsIgnoreCase(query)) continue;
            if (int(i) == preferred) row = int(results.size());
            results.push_back(int(i));
        }
        list.updateContent();
        list.selectRow(row >= 0 ? row : (results.empty() ? -1 : 0));
        selectedRowsChanged(list.getSelectedRow());
        summary.setText(results.empty() ? utf(labels.empty)
            : juce::String(results.size()) + " / " + juce::String(entries.size()), juce::dontSendNotification);
        list.repaint();
    }

    const Labels& labels;
    std::vector<Entry> entries;
    std::vector<juce::String> searchable;
    std::vector<int> results;
    juce::TextEditor search, details;
    juce::ComboBox source;
    juce::Label searchLabel, summary;
    juce::ListBox list;
    juce::TextButton listen, stop, select, reuse, close;
};
