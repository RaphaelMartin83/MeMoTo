#ifndef MERMAIDDATA_H
#define MERMAIDDATA_H

// What is kept from mermaid without being displayed, in the m_Mermaid of the models.
// The importers fill it, and the exporters write it back.

// About an item
namespace MermaidItemData
{
    // When it is not the one its name gives
    static constexpr const char* IDENTIFIER = "Identifier";
    // The background as it was written, when MeMoTo can't write it the same way
    static constexpr const char* FILL = "Fill";
    // The properties of the style, but the background
    static constexpr const char* STYLE = "Style";
    static constexpr const char* CSS_CLASSES = "CssClasses";
    // Links and callbacks: the lines, without the identifier
    static constexpr const char* ACTIONS = "Actions";
    // The lines above the item
    static constexpr const char* COMMENTS = "Comments";
    static constexpr const char* DIRECTION = "Direction";
    // Of a namespace, when it is not its name. The one of the namespace it is in is not repeated.
    static constexpr const char* NAMESPACE = "Namespace";
    // Of a note
    static constexpr const char* SIDE = "Side";
    // Of a transition, when MeMoTo does not write it the same way
    static constexpr const char* LABEL = "Label";
}

// About a diagram
namespace MermaidDiagramData
{
    // Title and configuration: the lines between ---
    static constexpr const char* FRONT_MATTER = "FrontMatter";
    // %%{...}%%
    static constexpr const char* DIRECTIVES = "Directives";
    static constexpr const char* COMMENTS = "Comments";
    // The lines, by keyword: direction, accTitle...
    static constexpr const char* OPTIONS = "Options";
    // The styles, by name
    static constexpr const char* CSS_CLASSES = "CssClasses";
}

#endif // MERMAIDDATA_H
