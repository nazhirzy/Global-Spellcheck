#include <iostream>
#include <windows.h>
#include <string>
#include <vector>
#include <sstream>
#include <hunspell/hunspell.hxx>

std::string readClipboard(){
    if (!OpenClipboard(NULL)) return "";

    HANDLE hData = GetClipboardData(CF_TEXT);
    if (hData == NULL) { 
        CloseClipboard(); 
        return ""; 
    }

    char* copyText = static_cast<char*>(GlobalLock(hData));
    if (copyText == NULL) {
        CloseClipboard();    
        return "";
    }

    std::string text(copyText);
    GlobalUnlock(hData);
    CloseClipboard();
    
    return text;
}

void writeClipboard(const std::string& text){
    if (!OpenClipboard(NULL)) return;
    EmptyClipboard();

    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, text.size() + 1);
    if (hMem == NULL) { 
        CloseClipboard(); 
        return; 
    }

    char* dst = static_cast<char*>(GlobalLock(hMem));
    memcpy(dst, text.c_str(), text.size() + 1);
    GlobalUnlock(hMem);

    SetClipboardData(CF_TEXT, hMem);
    CloseClipboard();
}

std::string correctWord(Hunspell& spell, const std::string& word){
    if(spell.spell(word)){return word;}

    std::vector<std::string> corrections = spell.suggest(word);
    if(corrections.empty()) return word;

    // add better way to choose suggestion rather than just top one
    return corrections[0];
}

std::string getCorrectedText(Hunspell& spell, const std::string& text){
    std::istringstream stream(text);
    std::string word;
    std::string result;
    while(stream >> word){
        if (!result.empty()) result += " ";
        result += correctWord(spell, word);
    }

    return result;
}

int main() {
    Hunspell spell(
        "C:/msys64/ucrt64/share/hunspell/en_US.aff",
        "C:/msys64/ucrt64/share/hunspell/en_US.dic"
    );

    if(!RegisterHotKey(NULL, 1, MOD_CONTROL | MOD_SHIFT, 'Z')){
        return 1;
    }

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        if (msg.message == WM_HOTKEY) {
            std::string text = readClipboard();
            if (text.empty()) continue;

            std::string corrected = getCorrectedText(spell, text);
            writeClipboard(corrected);

            std::cout << "Original:  " << text << std::endl;
            std::cout << "Corrected: " << corrected << std::endl;
        }
    }
    UnregisterHotKey(NULL, 1);

    return 0;
}