#include <iostream>
#include <windows.h>
#include <string>

int main() {
    if(!RegisterHotKey(NULL, 1, MOD_CONTROL | MOD_SHIFT, 'Z')){
        return 1;
    }

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        if (msg.message == WM_HOTKEY) {
            if (!OpenClipboard(NULL)) continue;

            HANDLE hData = GetClipboardData(CF_TEXT);
            if (hData != NULL) {
                char* copyText = static_cast<char*>(GlobalLock(hData));
                if (copyText != NULL) {
                    std::string text(copyText);
                    GlobalUnlock(hData);
                    CloseClipboard();

                    // TEMPORARY : replace with spellcheck
                    for (char& c : text) c = toupper(c);

                    if (!OpenClipboard(NULL)) continue;
                    EmptyClipboard();

                    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, text.size() + 1);
                    if (hMem == NULL) { CloseClipboard(); continue; }

                    char* dst = static_cast<char*>(GlobalLock(hMem));
                    memcpy(dst, text.c_str(), text.size() + 1);
                    GlobalUnlock(hMem);

                    SetClipboardData(CF_TEXT, hMem);
                    CloseClipboard();

                    std::cout << "Done: " << text << std::endl;
                }
            }

            CloseClipboard();
        }
    }

    UnregisterHotKey(NULL, 1);

    return 0;
}