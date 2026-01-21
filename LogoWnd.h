#if !defined(AFX_LOGOWND_H__E29922CB_40C2_4298_91CA_20E9D1363D1C__INCLUDED_)
#define AFX_LOGOWND_H__E29922CB_40C2_4298_91CA_20E9D1363D1C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// LogoWnd.h : header file
//

#define IDC_LOGOWND		5100

/////////////////////////////////////////////////////////////////////////////
// CLogoWnd window

class CLogoWnd : public CStatic
{
// Construction
public:
	CLogoWnd();

// Attributes
public:

// Operations
public:
	BOOL CreateWnd(CRect& rc, CWnd* pParentWnd, int nIndex);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLogoWnd)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CLogoWnd();

	// Generated message map functions
protected:
	//{{AFX_MSG(CLogoWnd)
	afx_msg void OnPaint();
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LOGOWND_H__E29922CB_40C2_4298_91CA_20E9D1363D1C__INCLUDED_)
