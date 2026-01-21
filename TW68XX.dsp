# Microsoft Developer Studio Project File - Name="TW68XX" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=TW68XX - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "TW68XX.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "TW68XX.mak" CFG="TW68XX - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "TW68XX - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "TW68XX - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "TW68XX - Win32 Release"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 5
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "x86\vc6\Release"
# PROP Intermediate_Dir "x86\vc6\Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_AFXDLL" /Yu"stdafx.h" /FD /c
# ADD CPP /nologo /MT /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x804 /d "NDEBUG" /d "_AFXDLL"
# ADD RSC /l 0x804 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /machine:I386
# ADD LINK32 libRender.lib /nologo /subsystem:windows /machine:I386 /out:"..\bin\vc6\x86\TW68XX.exe" /libpath:"..\lib\vc6\x86"

!ELSEIF  "$(CFG)" == "TW68XX - Win32 Debug"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 5
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "x86\vc6\Debug"
# PROP Intermediate_Dir "x86\vc6\Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_AFXDLL" /Yu"stdafx.h" /FD /GZ /c
# ADD CPP /nologo /MTd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /Yu"stdafx.h" /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x804 /d "_DEBUG" /d "_AFXDLL"
# ADD RSC /l 0x804 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept
# ADD LINK32 libRenderD.lib /nologo /subsystem:windows /debug /machine:I386 /out:"..\bin\vc6\x86\TW68XX.exe" /pdbtype:sept /libpath:"..\lib\vc6\x86"

!ENDIF 

# Begin Target

# Name "TW68XX - Win32 Release"
# Name "TW68XX - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=.\BlackStripeDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\BoardPage.cpp
# End Source File
# Begin Source File

SOURCE=.\Border.cpp
# End Source File
# Begin Source File

SOURCE=.\Channel.cpp
# End Source File
# Begin Source File

SOURCE=.\ChannelPage.cpp
# End Source File
# Begin Source File

SOURCE=.\CopyToDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\DevicePage.cpp
# End Source File
# Begin Source File

SOURCE=.\Field2.cpp
# End Source File
# Begin Source File

SOURCE=.\Field2Dlg.cpp
# End Source File
# Begin Source File

SOURCE=.\LogoWnd.cpp
# End Source File
# Begin Source File

SOURCE=.\OptionDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\StdAfx.cpp
# ADD CPP /Yc"stdafx.h"
# End Source File
# Begin Source File

SOURCE=.\SubDevicePage.cpp
# End Source File
# Begin Source File

SOURCE=.\Thread.cpp
# End Source File
# Begin Source File

SOURCE=.\Title.cpp
# End Source File
# Begin Source File

SOURCE=.\TW68XX.cpp
# End Source File
# Begin Source File

SOURCE=.\TW68XX.rc
# End Source File
# Begin Source File

SOURCE=.\TW68XXDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\VideoWnd.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=.\AviWriter.h
# End Source File
# Begin Source File

SOURCE=.\BlackStripeDlg.h
# End Source File
# Begin Source File

SOURCE=.\BoardPage.h
# End Source File
# Begin Source File

SOURCE=.\Border.h
# End Source File
# Begin Source File

SOURCE=.\Channel.h
# End Source File
# Begin Source File

SOURCE=.\ChannelPage.h
# End Source File
# Begin Source File

SOURCE=.\CopyToDlg.h
# End Source File
# Begin Source File

SOURCE=.\DevicePage.h
# End Source File
# Begin Source File

SOURCE=.\Field2.h
# End Source File
# Begin Source File

SOURCE=.\Field2Dlg.h
# End Source File
# Begin Source File

SOURCE=.\LogoWnd.h
# End Source File
# Begin Source File

SOURCE=.\OptionDlg.h
# End Source File
# Begin Source File

SOURCE=.\OptionPage.h
# End Source File
# Begin Source File

SOURCE=.\PlayWave.h
# End Source File
# Begin Source File

SOURCE=.\Resource.h
# End Source File
# Begin Source File

SOURCE=.\StdAfx.h
# End Source File
# Begin Source File

SOURCE=.\SubDevicePage.h
# End Source File
# Begin Source File

SOURCE=.\Surface.h
# End Source File
# Begin Source File

SOURCE=.\Thread.h
# End Source File
# Begin Source File

SOURCE=.\Title.h
# End Source File
# Begin Source File

SOURCE=.\TW68XX.h
# End Source File
# Begin Source File

SOURCE=.\TW68XXDlg.h
# End Source File
# Begin Source File

SOURCE=.\TWSDK_T.h
# End Source File
# Begin Source File

SOURCE=.\VideoOut.h
# End Source File
# Begin Source File

SOURCE=.\VideoWnd.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=.\res\TW68XX.ico
# End Source File
# Begin Source File

SOURCE=.\res\TW68XX.rc2
# End Source File
# End Group
# Begin Source File

SOURCE=.\ReadMe.txt
# End Source File
# End Target
# End Project
