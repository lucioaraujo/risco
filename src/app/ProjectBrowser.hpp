// SPDX-License-Identifier: AGPL-3.0-or-later
// Copyright (C) 2026 Lúcio de Araújo
#pragma once

#include "ProjectLibrary.hpp"
#include <juce_gui_basics/juce_gui_basics.h>
#include <functional>
#include <initializer_list>
#include <utility>

class ProjectBrowser final : public juce::Component, private juce::ListBoxModel {
public:
    ProjectBrowser(std::vector<ProjectLibraryEntry> index, const std::vector<ProjectLibraryGroup>& groups,
                   const juce::String& initialGroup, int language)
        : copy(translations[static_cast<size_t>(juce::jlimit(0, 3, language - 1))]),
          entries(std::move(index)), results("cells", this) {
        for (auto* child : std::initializer_list<juce::Component*>{
                 &searchLabel, &search, &filter, &summary, &results, &selected, &listen, &stop, &import, &sources, &close})
            addAndMakeVisible(child);
        searchLabel.setText(utf(copy.searchLabel), juce::dontSendNotification);
        search.setTitle(utf(copy.search));
        search.setTooltip(utf(copy.search));
        search.setTextToShowWhenEmpty(utf(copy.search), juce::Colour(0xff506477));
        search.setInputRestrictions(128);
        search.onTextChange = [this] { refresh(); };
        search.onEscapeKey = [this] { closeBrowser(); };
        search.onReturnKey = [this] { if (!matches.empty()) results.grabKeyboardFocus(); };
        filter.addItem(utf(copy.allProjects), 1);
        int nextFilter = 2;
        int selectedFilter = 1;
        for (const auto& entry : entries) {
            juce::StringArray paths;
            paths.add(text(entry.canonicalPath));
            filters.push_back(std::move(paths));
            filter.addItem(text(entry.displayName), nextFilter++);
        }
        if (!groups.empty()) filter.addSeparator();
        for (const auto& group : groups) {
            filters.push_back(group.sources);
            filter.addItem(utf(copy.group) + " " + group.name, nextFilter);
            if (group.name == initialGroup) selectedFilter = nextFilter;
            ++nextFilter;
        }
        filter.setSelectedId(selectedFilter, juce::dontSendNotification);
        filter.onChange = [this] { refresh(); };
        results.setRowHeight(27);
        results.setColour(juce::ListBox::backgroundColourId, juce::Colour(0xff0e1c2b));
        for (auto* label : {&searchLabel, &summary, &selected})
            label->setColour(juce::Label::textColourId, juce::Colour(0xffb2cbdc));
        listen.setButtonText(utf(copy.listen));
        stop.setButtonText(utf(copy.stop));
        stop.setEnabled(false);
        import.setButtonText(utf(copy.import));
        import.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff287e73));
        sources.setButtonText(utf(copy.sources));
        close.setButtonText(utf(copy.close));
        listen.onClick = [this] { listenToSelection(); };
        stop.onClick = [this] { if (onStop) onStop(); };
        import.onClick = [this] { if (const auto* item = selection(); item && onImport) onImport(*item); };
        sources.onClick = [this] { if (onSources) onSources(sources); };
        close.onClick = [this] { closeBrowser(); };
        setAlwaysOnTop(true);
        refresh();
    }

    void focusSearch() { search.grabKeyboardFocus(); }
    void setFeedback(const juce::String& message) { summary.setText(message, juce::dontSendNotification); }
    void setAuditionActive(bool active) { stop.setEnabled(active); }

    std::function<void(const ProjectLibraryMatch&)> onListen, onImport;
    std::function<void(juce::Component&)> onSources;
    std::function<void()> onStop, onClose;

private:
    struct Copy {
        const char *title, *searchLabel, *search, *allProjects, *group, *listen, *stop;
        const char *import, *sources, *close, *empty, *noMatch, *cellCount;
    };
    static constexpr Copy translations[] = {
        {"Repertório de projetos", "Buscar", "Buscar células ou projetos", "Todos os projetos", "Grupo", "Ouvir", "Parar",
         "Importar para o banco", "Fontes…", "Fechar", "Use Fontes para adicionar ou reindexar projetos.", "Nenhuma célula encontrada.", "Células"},
        {"Project library", "Search", "Search cells or projects", "All projects", "Group", "Listen", "Stop",
         "Import to bank", "Sources…", "Close", "Use Sources to add or reindex projects.", "No cells found.", "Cells"},
        {"Répertoire de projets", "Chercher", "Chercher cellules ou projets", "Tous les projets", "Groupe", "Écouter", "Arrêter",
         "Importer en banque", "Sources…", "Fermer", "Utilisez Sources pour ajouter ou réindexer des projets.", "Aucune cellule trouvée.", "Cellules"},
        {"Repertorio de proyectos", "Buscar", "Buscar células o proyectos", "Todos los proyectos", "Grupo", "Oír", "Parar",
         "Importar al banco", "Fuentes…", "Cerrar", "Use Fuentes para añadir o reindexar proyectos.", "No se encontraron células.", "Células"}
    };

    static juce::String utf(const char* value) { return juce::String::fromUTF8(value); }
    static juce::String text(const std::string& value) { return utf(value.c_str()); }
    juce::Rectangle<int> panel() const {
        return getLocalBounds().withSizeKeepingCentre(std::min(800, getWidth() - 36), std::min(520, getHeight() - 36));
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
        g.drawText(utf(copy.title), panel().reduced(20).removeFromTop(32), juce::Justification::centredLeft);
    }

    void resized() override {
        auto area = panel().reduced(20);
        auto heading = area.removeFromTop(32);
        close.setBounds(heading.removeFromRight(84));
        heading.removeFromRight(8);
        sources.setBounds(heading.removeFromRight(96));
        area.removeFromTop(10);
        auto controls = area.removeFromTop(30);
        filter.setBounds(controls.removeFromRight(244));
        controls.removeFromRight(8);
        searchLabel.setBounds(controls.removeFromLeft(72));
        search.setBounds(controls);
        summary.setBounds(area.removeFromTop(25));
        auto buttons = area.removeFromBottom(32);
        listen.setBounds(buttons.removeFromLeft(98));
        buttons.removeFromLeft(8);
        stop.setBounds(buttons.removeFromLeft(86));
        import.setBounds(buttons.removeFromRight(180));
        selected.setBounds(area.removeFromBottom(28));
        results.setBounds(area);
    }

    bool keyPressed(const juce::KeyPress& key) override {
        if (key != juce::KeyPress::escapeKey) return false;
        closeBrowser();
        return true;
    }

    void closeBrowser() { if (onClose) onClose(); }
    int getNumRows() override { return int(matches.size()); }
    const ProjectLibraryMatch* at(int row) const {
        return row >= 0 && row < int(matches.size()) ? &matches[static_cast<size_t>(row)] : nullptr;
    }
    const ProjectLibraryMatch* selection() const { return at(results.getSelectedRow()); }

    void paintListBoxItem(int row, juce::Graphics& g, int width, int height, bool active) override {
        const auto* match = at(row);
        if (!match) return;
        if (active || row % 2 != 0) g.fillAll(juce::Colour(active ? 0xff265468 : 0xff17283a));
        const auto& cell = match->song->bank[static_cast<size_t>(match->cellIndex)];
        auto bounds = juce::Rectangle<int>(0, 0, width, height).reduced(10, 0);
        const auto name = bounds.removeFromLeft(bounds.getWidth() * 55 / 100);
        g.setColour(juce::Colour(0xffe0f6ff));
        g.setFont(juce::Font(juce::FontOptions(14.0f, juce::Font::bold)));
        g.drawText(text(cell.name) + " #" + juce::String(cell.id), name, juce::Justification::centredLeft, true);
        g.setColour(juce::Colour(0xffb2cbdc));
        g.setFont(juce::Font(juce::FontOptions(13.0f)));
        g.drawText(text(match->displayName), bounds, juce::Justification::centredLeft, true);
    }

    void selectedRowsChanged(int) override {
        const auto* match = selection();
        listen.setEnabled(match != nullptr);
        import.setEnabled(match != nullptr);
        if (!match) {
            selected.setText({}, juce::dontSendNotification);
            selected.setTooltip({});
            return;
        }
        const auto& cell = match->song->bank[static_cast<size_t>(match->cellIndex)];
        auto detail = text(match->displayName) + utf(" · ") + text(cell.name) + " #" + juce::String(cell.id);
        if (!cell.formulaOrigin.author.empty()) detail += utf(" · ") + text(cell.formulaOrigin.author);
        selected.setText(detail, juce::dontSendNotification);
        selected.setTooltip(text(match->description));
    }

    void listenToSelection() { if (const auto* item = selection(); item && onListen) onListen(*item); }
    void returnKeyPressed(int row) override { if (at(row)) listenToSelection(); }
    void listBoxItemDoubleClicked(int row, const juce::MouseEvent&) override { if (at(row)) listenToSelection(); }

    void refresh() {
        const auto filterIndex = filter.getSelectedId() - 2;
        const auto* paths = filterIndex >= 0 ? &filters[static_cast<size_t>(filterIndex)] : nullptr;
        matches = searchProjectLibraries(entries, search.getText(), 8 * risco::Song::bankCapacity, paths);
        results.updateContent();
        results.selectRow(matches.empty() ? -1 : 0);
        selectedRowsChanged(results.getSelectedRow());
        setFeedback(entries.empty() ? utf(copy.empty) : matches.empty() ? utf(copy.noMatch)
                                     : utf(copy.cellCount) + utf(" · ") + juce::String(matches.size()));
        results.repaint();
    }

    const Copy& copy;
    std::vector<ProjectLibraryEntry> entries;
    std::vector<juce::StringArray> filters;
    std::vector<ProjectLibraryMatch> matches;
    juce::TextEditor search;
    juce::ComboBox filter;
    juce::Label searchLabel, summary, selected;
    juce::ListBox results;
    juce::TextButton listen, stop, import, sources, close;
};
