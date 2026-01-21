//////////////////////////////////////////////////////////////////////
// Thread.cpp: implementation of the CThread class.
// 线程类
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include <windows.h>
#include <process.h>
#include "Thread.h"

#define SAFE_CLOSE_HANDLE(h) {if((h) && (h)!=(HANDLE)-1) {CloseHandle(h);h=NULL;}}

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CThread::CThread() :
m_hThread(NULL),
m_bExit(TRUE)
{
	m_hEvt[EVT_EXIT] = CreateEvent(NULL, FALSE, FALSE, NULL);
	m_hEvt[EVT_DATA] = CreateEvent(NULL, FALSE, FALSE, NULL);
}

CThread::~CThread()
{
	Exit();
	SAFE_CLOSE_HANDLE(m_hEvt[EVT_DATA]);
	SAFE_CLOSE_HANDLE(m_hEvt[EVT_EXIT]);
}

//---------------------------------------------------
// 创建线程
//---------------------------------------------------
BOOL CThread::Create()
{
	unsigned int nThreadID;
	CrScopedLock autoLock(&m_lockExit);

	m_bExit = FALSE;
	if(m_hThread || (m_hEvt[EVT_EXIT]==NULL)) {
		return FALSE;
	}

	//注意：这里必须要reset这两个Event，否则可能出现上一次
	//启动线程时EVT_EXT仍然还有效而导致线程直接退出的现象
	ResetEvent(m_hEvt[EVT_EXIT]);
	ResetEvent(m_hEvt[EVT_DATA]);
	m_hThread = (HANDLE)_beginthreadex( NULL,
										0,
										ThreadProc,
										this,
										0,
										&nThreadID);
	if(m_hThread==NULL) {
		return FALSE;
	}

	return TRUE;
}

//---------------------------------------------------
// 线程退出
//---------------------------------------------------
void CThread::Exit(ULONG maxWait)
{
	HANDLE hThread = NULL;
	{
		CrScopedLock autoLock(&m_lockExit);
		hThread = m_hThread;
		m_bExit = TRUE;
		SetEvent(m_hEvt[EVT_EXIT]);
	}
	if(hThread) {
		if(WaitForSingleObject(hThread, maxWait) == WAIT_TIMEOUT) {
			TerminateThread(hThread, 1);
		}

		//注意：这里必须要reset这两个Event，否则可能出现下一次
		//启动线程时EVT_EXT仍然还有效而导致线程直接退出的现象
		CrScopedLock autoLock(&m_lockExit);
		ResetEvent(m_hEvt[EVT_EXIT]);
		ResetEvent(m_hEvt[EVT_DATA]);
		
		CloseHandle(m_hThread);
		m_hThread = NULL;
	}
}

//---------------------------------------------------
// 线程过程
//---------------------------------------------------
UINT CThread::ThreadProc(LPVOID pParam)
{
	CThread* pSelf = (CThread*)pParam;

	{
		CrScopedLock autoLock(&pSelf->m_lockExit);
		pSelf->OnCreate();
	}

	UINT ret = pSelf->DoWork();

	if(ret==0) {
		ret = pSelf->OnExit();
	}
	else {
		pSelf->OnExit();
	}

	{
		CrScopedLock autoLock(&pSelf->m_lockExit);
		//pSelf->m_hThread = NULL; 这里不要赋值，应该在Exit中CloseHandle线程句柄，否则造成句柄泄漏
		pSelf->m_bExit = TRUE;
	}

	return ret;
}

//---------------------------------------------------
// 线程工作启动函数
//---------------------------------------------------
UINT CThread::DoWork()
{
	DWORD dwWait = 0;
	BOOL  bExit = FALSE;
	if(!PrepareRun()) {
		return 1;
	}

	while(!bExit) {
		dwWait = WaitForMultipleObjects(EVT_NUM, m_hEvt, FALSE, 30);
		bExit = IsExit();
		if(bExit || (dwWait == (WAIT_OBJECT_0+EVT_EXIT))) {
			break;
		}
		else if(dwWait == WAIT_TIMEOUT) {
//			continue;
		}

		if(Run() != 0) {
			return 2;
		}
	}

	return 0;
}

//---------------------------------------------------
// 线程具体工作准备函数
//---------------------------------------------------
BOOL CThread::PrepareRun()
{
	return TRUE;
}

//---------------------------------------------------
// 线程具体工作函数
//---------------------------------------------------
UINT CThread::Run()
{
	return 0;
}

//---------------------------------------------------
// 线程退出准备函数
//---------------------------------------------------
UINT CThread::OnExit()
{
	return 0;
}
