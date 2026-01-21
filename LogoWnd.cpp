// LogoWnd.cpp : implementation file
//

#include "stdafx.h"
#include "tw68xx.h"
#include "tw68xxdlg.h"
#include "LogoWnd.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CLogoWnd

CLogoWnd::CLogoWnd()
{
}

CLogoWnd::~CLogoWnd()
{
}


BEGIN_MESSAGE_MAP(CLogoWnd, CStatic)
	//{{AFX_MSG_MAP(CLogoWnd)
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CLogoWnd message handlers

BOOL CLogoWnd::CreateWnd(CRect& rc, CWnd* pParentWnd, int nIndex)
{
	BOOL ret = CStatic::CreateEx( /*WS_EX_STATICEDGE|*/WS_EX_NOPARENTNOTIFY, 
		_T("STATIC"), 
		NULL, 
		WS_CHILD|WS_VISIBLE|SS_NOTIFY, 
		rc, 
		pParentWnd,
		IDC_LOGOWND+nIndex, 
		NULL);
	
	return ret;
}

void CLogoWnd::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	CRect rc;
	
	GetWindowRect(&rc);
	CField2::m_vOut->Draw(((CTW68XXDlg*)AfxGetMainWnd())->LogoSurface()->GetDDrawSurface(), GetSafeHwnd(), rc, NULL);

	//TRACE(TEXT("CLogoWnd OnPaint()...\n"));
	
	// Do not call CStatic::OnPaint() for painting messages
}