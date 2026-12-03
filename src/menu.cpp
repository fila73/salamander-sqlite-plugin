// SPDX-FileCopyrightText: 2026 Open Salamander Authors & Red Salamander Authors
// SPDX-FileContributor: Ported to Open Salamander framework by fila73
// SPDX-License-Identifier: GPL-2.0-or-later

#include "precomp.h"

DWORD WINAPI CPluginInterfaceForMenuExt::GetMenuItemState(int id, DWORD eventMask)
{
    return 0;
}

BOOL WINAPI CPluginInterfaceForMenuExt::ExecuteMenuItem(CSalamanderForOperationsAbstract* salamander,
                                                        HWND parent, int id, DWORD eventMask)
{
    if (id == CM_PLUGIN_HELP)
    {
        OpenPluginHelp(parent);
        return FALSE;
    }
    if (id == CM_OPEN_SQLITE_DB)
    {
        OPENFILENAMEA ofn;
        char szFile[MAX_PATH] = "";
        ZeroMemory(&ofn, sizeof(ofn));
        ofn.lStructSize = sizeof(ofn);
        ofn.hwndOwner = parent;
        ofn.lpstrFile = szFile;
        ofn.nMaxFile = sizeof(szFile);
        ofn.lpstrFilter = LoadStr(IDS_OPEN_DB_FILTER);
        ofn.nFilterIndex = 1;
        ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;
        char title[200];
        lstrcpyn(title, LoadStr(IDS_OPEN_DB_TITLE), 200);
        ofn.lpstrTitle = title;

        if (GetOpenFileNameA(&ofn))
        {
            InterfaceForViewer.ViewFile(szFile, -1, -1, -1, -1, SW_SHOWNORMAL, FALSE, FALSE, NULL, NULL, NULL, -1, -1);
        }
        return FALSE; // the command does not work with the panel selection
    }
    return FALSE;
}

BOOL WINAPI CPluginInterfaceForMenuExt::HelpForMenuItem(HWND parent, int id)
{
    // F1 on a plugin menu item: "Open SQLite Database..." opens its topic, other items the contents
    OpenPluginHelp(parent, id == CM_OPEN_SQLITE_DB ? IDH_OPEN_DB : 0);
    return TRUE;
}

void WINAPI CPluginInterfaceForMenuExt::BuildMenu(HWND parent, CSalamanderBuildMenuAbstract* salamander)
{
    // not used: the plugin does not set FUNCTION_DYNAMICMENUEXT, its menu items are added in Connect()
}
