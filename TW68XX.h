// TW68XX.h : PROJECT_NAME Ӧ�ó������ͷ�ļ�
//

#pragma once

#ifndef __AFXWIN_H__
	#error "�ڰ������ļ�֮ǰ������stdafx.h�������� PCH �ļ�"
#endif

#include "resource.h"		// ������


// CTW68XXApp:
// �йش����ʵ�֣������ TW68XX.cpp
//

class CTW68XXApp : public CWinApp
{
public:
	CTW68XXApp();

// ��д
	public:
	virtual BOOL InitInstance();
	virtual int ExitInstance(); // return app exit code

// ʵ��

	DECLARE_MESSAGE_MAP()
};

extern CTW68XXApp theApp;