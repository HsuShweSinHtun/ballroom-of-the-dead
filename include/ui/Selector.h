// Selector.h - a menu with a "->" cursor. Move with arrow keys (or W/A/S/D),
// choose with Enter or Space.
#pragma once

#include <functional>
#include <string>
#include <vector>
#include "ui/Console.h"
#include "inputs/Keyboard.h"

struct SelectorParams {
    int x = 20;
    int y = 10;
    int columns = 1;
    int spacingX = 20;
    int spacingY = 2;
    std::string cursor = "->";
};

class Selector {
public:
    Selector(Console& console, Keyboard& keyboard, std::vector<std::string> items,
             SelectorParams params = SelectorParams());

    void SetData(const std::vector<std::string>& items);
    std::vector<std::string>& GetData() { return m_Items; }
    void SetSelectionFunc(std::function<void(int)> onSelect) { m_OnSelect = onSelect; }
    void SetItemColorFunc(std::function<int(int)> colorFunc) { m_ColorFunc = colorFunc; }

    void ShowCursor() { m_bShowCursor = true; }
    void HideCursor() { m_bShowCursor = false; }
    int GetIndex() const { return m_Index; }
    void SetIndex(int index);

    void ProcessInputs();
    void Draw();

private:
    Console& m_Console;
    Keyboard& m_Keyboard;
    std::vector<std::string> m_Items;
    SelectorParams m_Params;
    std::function<void(int)> m_OnSelect;
    std::function<int(int)> m_ColorFunc;
    bool m_bShowCursor;
    int m_Index;

    void MoveVertical(int direction);
    void MoveHorizontal(int direction);
};
