#ifndef PLUGINDEFINITION_H
#define PLUGINDEFINITION_H

#include "PluginInterface.h"

//
// Nome do plugin
//
const TCHAR NPP_PLUGIN_NAME[] = TEXT("NppExtractLines");

//
// Identificadores de comandos
//
enum {
    FUNC_EXTRACT_TO_TAB = 0,
    FUNC_EXTRACT_NOT_TO_TAB,
    FUNC_EXTRACT_TO_CLIPBOARD,
    FUNC_EXTRACT_NOT_TO_CLIPBOARD,
    FUNC_TOGGLE_CASE_SENSITIVITY,
    nbFunc
};

//
// Ciclo de vida do plugin
//
void pluginInit(HANDLE hModule);
void pluginCleanUp();
void commandMenuInit();
void commandMenuCleanUp();
bool setCommand(size_t index, TCHAR *cmdName, PFUNCPLUGINCMD pFunc, ShortcutKey *sk = NULL, bool checkOnInit = false);

//
// Funções associadas aos comandos do menu
//
void extractLinesWithSelectionToTab();
void extractLinesWithoutSelectionToTab();
void extractLinesWithSelectionToClipboard();
void extractLinesWithoutSelectionToClipboard();
void toggleCaseSensitive();

#endif // PLUGINDEFINITION_H
