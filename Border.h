#if !defined(AFX_BORDER_H__1BD8A99F_00D5_438A_BFBA_24AABBD07EA1__INCLUDED_)
#define AFX_BORDER_H__1BD8A99F_00D5_438A_BFBA_24AABBD07EA1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Border.h : header file
//

#define BORDER_BOLD		2

/////////////////////////////////////////////////////////////////////////////
// CBorder window

class CBorder : public CDialog
{
// Construction
public:
	CBorder();

	enum { bsTop, bsBottom, bsLeft, bsRight };

// Attributes
protected:
	CBrush	m_bkBrush;
	int		m_bsType;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CBorder)
	virtual void OnCancel();
	virtual void OnOK();
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CBorder();

	bool CreateWnd(CWnd* pParentWnd, int bsType, COLORREF color);
	bool MoveTo(CRect rc);

	// Generated message map functions
protected:
	//{{AFX_MSG(CBorder)
	afx_msg HBRUSH CtlColor(CDC* pDC, UINT nCtlColor);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_BORDER_H__1BD8A99F_00D5_438A_BFBA_24AABBD07EA1__INCLUDED_)
