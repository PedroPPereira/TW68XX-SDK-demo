// TW68XX.cpp : ����Ӧ�ó��������Ϊ��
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


// CTW68XXApp ����

CTW68XXApp::CTW68XXApp()
{
	// TODO: �ڴ˴����ӹ�����룬
	// ��������Ҫ�ĳ�ʼ�������� InitInstance ��
}


// Ψһ��һ�� CTW68XXApp ����

CTW68XXApp theApp;


// CTW68XXApp ��ʼ��

BOOL CTW68XXApp::InitInstance()
{
	// ���һ�������� Windows XP �ϵ�Ӧ�ó����嵥ָ��Ҫ
	// ʹ�� ComCtl32.dll �汾 6 ����߰汾�����ÿ��ӻ���ʽ��
	//����Ҫ InitCommonControlsEx()�����򣬽��޷��������ڡ�
	INITCOMMONCONTROLSEX InitCtrls;
	InitCtrls.dwSize = sizeof(InitCtrls);
	// ��������Ϊ��������Ҫ��Ӧ�ó�����ʹ�õ�
	// �����ؼ��ࡣ
	InitCtrls.dwICC = ICC_WIN95_CLASSES;
	InitCommonControlsEx(&InitCtrls);

	CWinApp::InitInstance();

	AfxEnableControlContainer();

	// ��׼��ʼ��
	// ���δʹ����Щ���ܲ�ϣ����С
	// ���տ�ִ���ļ��Ĵ�С����Ӧ�Ƴ�����
	// ����Ҫ���ض���ʼ������
	// �������ڴ洢���õ�ע�����
	// TODO: Ӧ�ʵ��޸ĸ��ַ�����
	// �����޸�Ϊ��˾����֯��
	//SetRegistryKey(_T("Ӧ�ó��������ɵı���Ӧ�ó���"));

	//����ʵ�����
	HANDLE   hMutex=::CreateMutex(NULL,TRUE,_T("TW68XXSingleInstanceMutex"));//FirstName�������ȡһ��Ψһ������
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
		// TODO: �ڴ˷��ô�����ʱ��
		//  ��ȷ�������رնԻ���Ĵ���
	}
	else if (nResponse == IDCANCEL)
	{
		// TODO: �ڴ˷��ô�����ʱ��
		//  ��ȡ�������رնԻ���Ĵ���
	}

#if(FK_68)
	for(i=0; i<FK_NUM; i++)
	{
		fk68[i].Exit();
	}
#endif

	CloseHandle(hMutex);

	// ���ڶԻ����ѹرգ����Խ����� FALSE �Ա��˳�Ӧ�ó���
	//  ����������Ӧ�ó������Ϣ�á�
	return FALSE;
}

int CTW68XXApp::ExitInstance()
{
	CField2::m_vOut = NULL;
	CChannel::UninitRender();

	return 0;
}

