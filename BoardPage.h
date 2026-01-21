#if !defined(AFX_BOARDPAGE_H__8D0D5A6B_CD6D_44BD_A97A_E32E0AD55A23__INCLUDED_)
#define AFX_BOARDPAGE_H__8D0D5A6B_CD6D_44BD_A97A_E32E0AD55A23__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// BoardPage.h : header file
//

#include "OptionPage.h"

/////////////////////////////////////////////////////////////////////////////
// CBoardPage dialog

class CBoardPage : public COptionPage
{
// Construction
public:
	CBoardPage(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CBoardPage)
	enum { IDD = IDD_BOARD_PAGE };
	CString	m_strValue;
	CString	m_strOffset;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CBoardPage)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HANDLE	m_hBoard;

	// Generated message map functions
	//{{AFX_MSG(CBoardPage)
	afx_msg void OnBtnRead();
	afx_msg void OnBtnWrite();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
		
public:
	virtual BOOL SetId(int nId);
	virtual BOOL Apply() { return TRUE; }
	virtual BOOL Apply2() { return TRUE; }
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_BOARDPAGE_H__8D0D5A6B_CD6D_44BD_A97A_E32E0AD55A23__INCLUDED_)
