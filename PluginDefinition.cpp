#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif

#include "PluginDefinition.h"
#include "menuCmdID.h"
#include <windows.h>
#include <shlwapi.h>
#include <shlobj.h>
#include <string>
#include <vector>
#include <algorithm>
#include <cstring>
#include <cwctype>
#include <filesystem>
#include <fstream>

// Estado global de sensibilidade a maiúsculas/minúsculas
bool g_caseSensitive = false;
TCHAR iniFilePath[MAX_PATH] = {0};

// Atalhos padrão de teclado
ShortcutKey* g_shortcuts[nbFunc] = {nullptr};

// Dados do Notepad++
FuncItem funcItem[nbFunc];
NppData nppData;

//
// Helpers de atalhos e Scintilla
//
static ShortcutKey* makeShortcut(bool ctrl, bool alt, bool shift, UCHAR key) {
    auto* sk = new ShortcutKey();
    sk->_isCtrl = ctrl;
    sk->_isAlt = alt;
    sk->_isShift = shift;
    sk->_key = key;
    return sk;
}

static HWND getCurrentScintilla() {
    int which = -1;
    ::SendMessage(nppData._nppHandle, NPPM_GETCURRENTSCINTILLA, 0, reinterpret_cast<LPARAM>(&which));
    return (which == 0) ? nppData._scintillaMainHandle : nppData._scintillaSecondHandle;
}

//
// Configuração (INI)
//
void initConfigPath() {
    TCHAR appDataPath[MAX_PATH] = {0};
    if (SUCCEEDED(SHGetFolderPath(NULL, CSIDL_APPDATA, NULL, SHGFP_TYPE_CURRENT, appDataPath))) {
        std::wstring dir = std::wstring(appDataPath) + L"\\NppExtractLines";

        std::error_code ec;
        std::filesystem::create_directories(dir, ec);
        if (ec) {
            OutputDebugStringW((L"Erro ao criar diretorio: " + std::wstring(ec.message().begin(), ec.message().end()) + L"\n").c_str());
        }

        wcscpy_s(iniFilePath, dir.c_str());
        wcscat_s(iniFilePath, L"\\NppExtractLines.ini");

        std::ifstream iniCheck(iniFilePath);
        if (!iniCheck.good()) {
            iniCheck.close();
            std::ofstream createIni(iniFilePath);
            if (createIni) {
                createIni << "[Settings]\nCaseSensitive=0\n";
                createIni.close();
            }
        } else {
            iniCheck.close();
        }
    }
}

void saveConfig() {
    WritePrivateProfileString(L"Settings", L"CaseSensitive", g_caseSensitive ? L"1" : L"0", iniFilePath);
}

void loadConfig() {
    wchar_t buf[8] = {0};
    GetPrivateProfileString(L"Settings", L"CaseSensitive", L"0", buf, 8, iniFilePath);
    g_caseSensitive = (wcscmp(buf, L"1") == 0);
}

//
// Inicialização do Plugin
//
void pluginInit(HANDLE /*hModule*/) {
    initConfigPath();
    loadConfig();

    // Atalhos de teclado padrão (customizáveis pelo Shortcut Mapper do Notepad++)
    g_shortcuts[FUNC_EXTRACT_TO_TAB] = makeShortcut(true, true, false, 'E');          // Ctrl + Alt + E
    g_shortcuts[FUNC_EXTRACT_NOT_TO_TAB] = makeShortcut(true, true, true, 'E');       // Ctrl + Alt + Shift + E
    g_shortcuts[FUNC_EXTRACT_TO_CLIPBOARD] = makeShortcut(true, true, false, 'C');    // Ctrl + Alt + C
    g_shortcuts[FUNC_EXTRACT_NOT_TO_CLIPBOARD] = makeShortcut(true, true, true, 'C'); // Ctrl + Alt + Shift + C

    setCommand(FUNC_EXTRACT_TO_TAB,
               const_cast<TCHAR*>(TEXT("Extrair linhas que CONTÊM a seleção (Nova Aba)")),
               extractLinesWithSelectionToTab,
               g_shortcuts[FUNC_EXTRACT_TO_TAB],
               false);
    setCommand(FUNC_EXTRACT_NOT_TO_TAB,
               const_cast<TCHAR*>(TEXT("Extrair linhas que NÃO CONTÊM a seleção (Nova Aba)")),
               extractLinesWithoutSelectionToTab,
               g_shortcuts[FUNC_EXTRACT_NOT_TO_TAB],
               false);
    setCommand(FUNC_EXTRACT_TO_CLIPBOARD,
               const_cast<TCHAR*>(TEXT("Copiar linhas que CONTÊM a seleção")),
               extractLinesWithSelectionToClipboard,
               g_shortcuts[FUNC_EXTRACT_TO_CLIPBOARD],
               false);
    setCommand(FUNC_EXTRACT_NOT_TO_CLIPBOARD,
               const_cast<TCHAR*>(TEXT("Copiar linhas que NÃO CONTÊM a seleção")),
               extractLinesWithoutSelectionToClipboard,
               g_shortcuts[FUNC_EXTRACT_NOT_TO_CLIPBOARD],
               false);
    setCommand(FUNC_TOGGLE_CASE_SENSITIVITY,
               const_cast<TCHAR*>(TEXT("Case Sensitive")),
               toggleCaseSensitive,
               nullptr,
               false);
}

void pluginCleanUp() {
}

void commandMenuInit() {
}

void commandMenuCleanUp() {
    for (size_t i = 0; i < nbFunc; ++i) {
        if (g_shortcuts[i]) {
            delete g_shortcuts[i];
            g_shortcuts[i] = nullptr;
        }
    }
}

bool setCommand(size_t index, TCHAR *cmdName, PFUNCPLUGINCMD pFunc, ShortcutKey *sk, bool checkOnInit) {
    if (index >= nbFunc || !pFunc)
        return false;

    wcscpy_s(funcItem[index]._itemName, cmdName);
    funcItem[index]._pFunc = pFunc;
    funcItem[index]._init2Check = checkOnInit;
    funcItem[index]._pShKey = sk;

    return true;
}

void toggleCaseSensitive() {
    g_caseSensitive = !g_caseSensitive;
    ::SendMessage(nppData._nppHandle, NPPM_SETMENUITEMCHECK, funcItem[FUNC_TOGGLE_CASE_SENSITIVITY]._cmdID, g_caseSensitive);
    saveConfig();
}

extern "C" __declspec(dllexport) void beNotified(SCNotification *notifyCode) {
    switch (notifyCode->nmhdr.code) {
        case NPPN_SHUTDOWN: {
            commandMenuCleanUp();
            break;
        }
        case NPPN_READY: {
            ::SendMessage(nppData._nppHandle, NPPM_SETMENUITEMCHECK,
                          funcItem[FUNC_TOGGLE_CASE_SENSITIVITY]._cmdID,
                          g_caseSensitive);
            break;
        }
        default:
            break;
    }
}

//
// Utilitários de String, Unicode e Área de Transferência
//
static std::wstring toWString(const char* str, size_t len, UINT codePage) {
    if (!str || len == 0)
        return std::wstring();

    int sizeNeeded = MultiByteToWideChar(codePage, 0, str, static_cast<int>(len), nullptr, 0);
    if (sizeNeeded <= 0)
        return std::wstring();

    std::wstring wstr(sizeNeeded, L'\0');
    MultiByteToWideChar(codePage, 0, str, static_cast<int>(len), &wstr[0], sizeNeeded);
    return wstr;
}

static bool containsSubstr(const std::wstring& text, const std::wstring& pattern, bool caseSensitive) {
    if (pattern.empty())
        return true;
    if (pattern.size() > text.size())
        return false;

    if (caseSensitive) {
        return text.find(pattern) != std::wstring::npos;
    }

    auto it = std::search(
        text.begin(), text.end(),
        pattern.begin(), pattern.end(),
        [](wchar_t c1, wchar_t c2) {
            return towlower(c1) == towlower(c2);
        }
    );
    return it != text.end();
}

static void copyTextToClipboard(const std::string& text, UINT codePage) {
    std::wstring wideText = toWString(text.data(), text.size(), codePage);
    size_t bytes = (wideText.size() + 1) * sizeof(wchar_t);

    HGLOBAL hMem = ::GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (!hMem) return;

    void* dst = ::GlobalLock(hMem);
    if (!dst) {
        ::GlobalFree(hMem);
        return;
    }
    std::memcpy(dst, wideText.c_str(), bytes);
    ::GlobalUnlock(hMem);

    if (::OpenClipboard(nppData._nppHandle)) {
        ::EmptyClipboard();
        if (!::SetClipboardData(CF_UNICODETEXT, hMem)) {
            ::GlobalFree(hMem);
        }
        ::CloseClipboard();
    } else {
        ::GlobalFree(hMem);
    }
}

static void openTextInNewTab(const std::string& text, UINT codePage, int eolMode) {
    ::SendMessage(nppData._nppHandle, NPPM_MENUCOMMAND, 0, IDM_FILE_NEW);

    HWND newScintilla = getCurrentScintilla();
    if (!newScintilla) return;

    ::SendMessage(newScintilla, SCI_SETCODEPAGE, (codePage == CP_UTF8) ? SC_CP_UTF8 : 0, 0);
    ::SendMessage(newScintilla, SCI_SETEOLMODE, eolMode, 0);
    ::SendMessage(newScintilla, SCI_SETTEXT, 0, reinterpret_cast<LPARAM>(text.c_str()));
    ::SendMessage(newScintilla, SCI_SETEMPTYSELECTION, 0, 0);
    ::SendMessage(newScintilla, SCI_SCROLLCARET, 0, 0);
}

//
// Lógica Principal de Extração de Linhas
//
static void extractLines(bool matchContaining, bool toClipboard) {
    HWND curScintilla = getCurrentScintilla();
    if (!curScintilla) return;

    // 1. Obter a seleção ativa
    int selStart = static_cast<int>(::SendMessage(curScintilla, SCI_GETSELECTIONSTART, 0, 0));
    int selEnd = static_cast<int>(::SendMessage(curScintilla, SCI_GETSELECTIONEND, 0, 0));
    int selLen = selEnd - selStart;
    if (selLen <= 0) {
        return; // Nenhuma seleção realizada
    }

    std::vector<char> selBuffer(selLen + 1, 0);
    ::SendMessage(curScintilla, SCI_GETSELTEXT, 0, reinterpret_cast<LPARAM>(selBuffer.data()));
    std::string keyword(selBuffer.data());
    if (keyword.empty()) {
        return;
    }

    // 2. Identificar CodePage e padrão de quebra de linha (EOL) do documento original
    UINT rawCodePage = static_cast<UINT>(::SendMessage(curScintilla, SCI_GETCODEPAGE, 0, 0));
    UINT codePage = (rawCodePage == 0) ? CP_ACP : rawCodePage;

    int eolMode = static_cast<int>(::SendMessage(curScintilla, SCI_GETEOLMODE, 0, 0));
    std::string eolStr;
    switch (eolMode) {
        case SC_EOL_CR:   eolStr = "\r"; break;
        case SC_EOL_LF:   eolStr = "\n"; break;
        case SC_EOL_CRLF:
        default:          eolStr = "\r\n"; break;
    }

    std::wstring patternW = toWString(keyword.data(), keyword.size(), codePage);

    // 3. Coletar linhas correspondentes sem alterar o documento original
    int numLines = static_cast<int>(::SendMessage(curScintilla, SCI_GETLINECOUNT, 0, 0));
    if (numLines <= 0) return;

    std::string result;
    std::vector<char> lineBuffer;
    int extractedCount = 0;

    for (int i = 0; i < numLines; ++i) {
        int lineLength = static_cast<int>(::SendMessage(curScintilla, SCI_LINELENGTH, i, 0));
        if (lineLength <= 0) continue;

        if (static_cast<int>(lineBuffer.size()) < lineLength + 1) {
            lineBuffer.resize(lineLength + 1);
        }

        ::SendMessage(curScintilla, SCI_GETLINE, i, reinterpret_cast<LPARAM>(lineBuffer.data()));
        lineBuffer[lineLength] = '\0';

        std::string line(lineBuffer.data(), lineLength);
        while (!line.empty() && (line.back() == '\r' || line.back() == '\n')) {
            line.pop_back();
        }

        std::wstring lineW = toWString(line.data(), line.size(), codePage);
        bool matched = containsSubstr(lineW, patternW, g_caseSensitive);

        if (matchContaining ? matched : !matched) {
            result.append(line);
            result.append(eolStr);
            extractedCount++;
        }
    }

    if (extractedCount == 0) {
        return;
    }

    // 4. Entregar resultado em nova aba ou na área de transferência
    if (toClipboard) {
        copyTextToClipboard(result, codePage);
    } else {
        openTextInNewTab(result, rawCodePage, eolMode);
    }
}

void extractLinesWithSelectionToTab() {
    extractLines(true, false);
}

void extractLinesWithoutSelectionToTab() {
    extractLines(false, false);
}

void extractLinesWithSelectionToClipboard() {
    extractLines(true, true);
}

void extractLinesWithoutSelectionToClipboard() {
    extractLines(false, true);
}
