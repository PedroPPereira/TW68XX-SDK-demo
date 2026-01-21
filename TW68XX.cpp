// TW68XX.cpp : 定义应用程序的类行为。
//

#include "stdafx.h"
#include "TW68XX.h"
#include "TW68XXDlg.h"
#include "Channel.h"
#include "Field2.h"
#include "Fk68.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CTW68XXApp

BEGIN_MESSAGE_MAP(CTW68XXApp, CWinApp)
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()


// CTW68XXApp 构造

CTW68XXApp::CTW68XXApp()
{
	// TODO: 在此处添加构造代码，
	// 将所有重要的初始化放置在 InitInstance 中
}


// 唯一的一个 CTW68XXApp 对象

CTW68XXApp theApp;


// CTW68XXApp 初始化

BOOL CTW68XXApp::InitInstance()
{
	// 如果一个运行在 Windows XP 上的应用程序清单指定要
	// 使用 ComCtl32.dll 版本 6 或更高版本来启用可视化方式，
	//则需要 InitCommonControlsEx()。否则，将无法创建窗口。
	INITCOMMONCONTROLSEX InitCtrls;
	InitCtrls.dwSize = sizeof(InitCtrls);
	// 将它设置为包括所有要在应用程序中使用的
	// 公共控件类。
	InitCtrls.dwICC = ICC_WIN95_CLASSES;
	InitCommonControlsEx(&InitCtrls);

	CWinApp::InitInstance();

	AfxEnableControlContainer();

	// 标准初始化
	// 如果未使用这些功能并希望减小
	// 最终可执行文件的大小，则应移除下列
	// 不需要的特定初始化例程
	// 更改用于存储设置的注册表项
	// TODO: 应适当修改该字符串，
	// 例如修改为公司或组织名
	//SetRegistryKey(_T("应用程序向导生成的本地应用程序"));

	//运行实例检测
	HANDLE   hMutex=::CreateMutex(NULL,TRUE,_T("TW68XXSingleInstanceMutex"));//FirstName可以随便取一个唯一的名字
	if (hMutex!=NULL)   
	{   
		if (GetLastError()==ERROR_ALREADY_EXISTS)   
		{   
			CloseHandle(hMutex);
			AfxMessageBox(IDS_ERR_SINGLE_INSTANCE);   
			return   FALSE;   
		}   
    }   

	CTW68XXDlg dlg;
	m_pMainWnd = &dlg;
	CField2::m_vOut = CChannel::InitRender();

#define FK_68	0
#if(FK_68)
#define FK_NUM	1
	CFk68	   fk68[FK_NUM];
	int i;
	for(i=0; i<FK_NUM; i++)
	{
		fk68[i].m_vOut = CField2::m_vOut;
		fk68[i].Create();
	}
#endif

	INT_PTR nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
		// TODO: 在此放置处理何时用
		//  “确定”来关闭对话框的代码
	}
	else if (nResponse == IDCANCEL)
	{
		// TODO: 在此放置处理何时用
		//  “取消”来关闭对话框的代码
	}

#if(FK_68)
	for(i=0; i<FK_NUM; i++)
	{
		fk68[i].Exit();
	}
#endif

	CloseHandle(hMutex);

	// 由于对话框已关闭，所以将返回 FALSE 以便退出应用程序，
	//  而不是启动应用程序的消息泵。
	return FALSE;
}

int CTW68XXApp::ExitInstance()
{
	CField2::m_vOut = NULL;
	CChannel::UninitRender();

	return 0;
}
