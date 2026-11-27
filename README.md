# NppExtractLines

[![Build and Release](https://github.com/gmneves/NppExtractLines/actions/workflows/build.yml/badge.svg)](https://github.com/gmneves/NppExtractLines/actions/workflows/build.yml)
[![GitHub Release](https://img.shields.io/github/v/release/gmneves/NppExtractLines?color=blue)](https://github.com/gmneves/NppExtractLines/releases/latest)
[![License: GPL v2](https://img.shields.io/badge/License-GPLv2-green.svg)](https://www.gnu.org/licenses/old-licenses/gpl-2.0.html)
[![Notepad++](https://img.shields.io/badge/Notepad%2B%2B-Plugin-success)](https://notepad-plus-plus.org/)

Um plugin rápido e leve para **Notepad++** que extrai todas as linhas que contêm (ou não contêm) o texto selecionado e as abre imediatamente em uma **nova aba** ou copia para a **área de transferência**, sem alterar o arquivo original.

---

## 🚀 Funcionalidades

- **Extrair linhas que CONTÊM a seleção (Nova Aba)**: Isola todas as linhas com o termo selecionado em uma nova aba limpa, preservando o arquivo original intacto.
- **Extrair linhas que NÃO CONTÊM a seleção (Nova Aba)**: Isola apenas as linhas que não possuem o termo selecionado em uma nova aba.
- **Copiar linhas que CONTÊM / NÃO CONTÊM a seleção**: Copia as linhas extraídas já formatadas (Unicode/UTF-16 e quebras de linha preservadas) diretamente para a área de transferência.
- **Sensibilidade a Maiúsculas/Minúsculas (*Case Sensitive*)**: Opção alternável no menu (persistida em `%APPDATA%\NppExtractLines\NppExtractLines.ini`).
- **Suporte Seguro a Unicode / UTF-8 e EOL**: Preserva codificação (UTF-8 / ANSI) e padrão de término de linha (`CRLF`, `LF` ou `CR`) na nova aba gerada.

---

## ⌨️ Atalhos de Teclado

| Comando | Atalho Padrão | Descrição |
| :--- | :--- | :--- |
| **Extrair linhas que CONTÊM a seleção (Nova Aba)** | `Ctrl + Alt + E` | Abre as linhas correspondentes em uma nova aba |
| **Extrair linhas que NÃO CONTÊM a seleção (Nova Aba)** | `Ctrl + Alt + Shift + E` | Abre as linhas não correspondentes em uma nova aba |
| **Copiar linhas que CONTÊM a seleção** | `Ctrl + Alt + C` | Copia as linhas correspondentes para a área de transferência |
| **Copiar linhas que NÃO CONTÊM a seleção** | `Ctrl + Alt + Shift + C` | Copia as linhas não correspondentes para a área de transferência |

*(Todos os atalhos podem ser customizados em **Configurações > Mapeador de atalhos... > Comandos de plug-in**.)*

---

## 🖱️ Menu de Contexto (Botão Direito do Mouse)

Para adicionar os comandos ao menu de contexto, edite `%APPDATA%\Notepad++\contextMenu.xml` dentro de `<ScintillaContextMenu>`:

```xml
        <!-- NppExtractLines plugin commands -->
        <Item id="0"/>
        <Item PluginEntryName="NppExtractLines" PluginCommandItemName="Extrair linhas que CONTÊM a seleção (Nova Aba)" ItemNameAs="Extrair linhas com a seleção (Nova Aba)" />
        <Item PluginEntryName="NppExtractLines" PluginCommandItemName="Extrair linhas que NÃO CONTÊM a seleção (Nova Aba)" ItemNameAs="Extrair linhas sem a seleção (Nova Aba)" />
        <Item PluginEntryName="NppExtractLines" PluginCommandItemName="Copiar linhas que CONTÊM a seleção" ItemNameAs="Copiar linhas com a seleção" />
        <Item PluginEntryName="NppExtractLines" PluginCommandItemName="Copiar linhas que NÃO CONTÊM a seleção" ItemNameAs="Copiar linhas sem a seleção" />
        <Item PluginEntryName="NppExtractLines" PluginCommandItemName="Case Sensitive" ItemNameAs="Case Sensitive" />
        <Item id="0"/>
```

---

## 📥 Instalação

1. Baixe a DLL correspondente à arquitetura do seu Notepad++ (**64-bit** `NppExtractLines-x64.dll` ou **32-bit** `NppExtractLines-x86.dll`).
2. Crie a pasta `NppExtractLines` dentro do diretório `plugins\` do Notepad++.
3. Renomeie o arquivo para `NppExtractLines.dll` e coloque em:
   ```text
   Notepad++\plugins\NppExtractLines\NppExtractLines.dll
   ```
4. Reinicie o Notepad++.

---

## 🛠️ Compilação

### Linux (MinGW-w64)
```bash
# 64-bit (x64)
make CXX=x86_64-w64-mingw32-g++ WINDRES=x86_64-w64-mingw32-windres

# 32-bit (x86)
make clean
make CXX=i686-w64-mingw32-g++ WINDRES=i686-w64-mingw32-windres
```

### Windows (MSYS2 / MinGW-w64)
```bash
make
```

---

## 📄 Licença

Este projeto é software livre, distribuído sob os termos da licença **GNU General Public License v2** (ou posterior).
