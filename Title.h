#if !defined(AFX_TITLE_H__1DB2DFEE_CD4F_4E2E_8820_D4F74D617EEE__INCLUDED_)
#define AFX_TITLE_H__1DB2DFEE_CD4F_4E2E_8820_D4F74D617EEE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Title.h : header file
//

#define TITLE_HEIGHT	18
#define TITLE_WIDTH		120

/////////////////////////////////////////////////////////////////////////////
// CTitle dialog

class CTitle : public CDialog
{
// Construction
public:
	CTitle();   // standard constructor

// Dialog Data
	//{{AFX_DATA(CTitle)
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

// Operations
public:
	virtual ~CTitle();

	bool CreateWnd(CWnd* pParentWnd, COLORREF color);
	void UpdateTitle(CString strTitle);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTitle)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnCancel();
	virtual void OnOK();
	//}}AFX_VIRTUAL

// Implementation
protected:
	CBrush	m_bkBrush;
	CString m_strTitle;

	// Generated message map functions
	//{{AFX_MSG(CTitle)
	afx_msg HBRUSH CtlColor(CDC* pDC, UINT nCtlColor);
	afx_msg void OnPaint();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TITLE_H__1DB2DFEE_CD4F_4E2E_8820_D4F74D617EEE__INCLUDED_)
