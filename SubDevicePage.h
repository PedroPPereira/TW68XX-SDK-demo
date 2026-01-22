#if !defined(AFX_SUBDEVICEPAGE_H__87D91257_CD40_45EF_9505_5D834F28CC15__INCLUDED_)
#define AFX_SUBDEVICEPAGE_H__87D91257_CD40_45EF_9505_5D834F28CC15__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SubDevicePage.h : header file
//

#include "OptionPage.h"

/////////////////////////////////////////////////////////////////////////////
// CSubDevicePage dialog

class CSubDevicePage : public COptionPage
{
// Construction
public:
	CSubDevicePage(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CSubDevicePage)
	enum { IDD = IDD_SUBDEVICE_PAGE };
	int		m_bField2;
	int		m_bInput1;
	int		m_bInput2;
	int		m_bInput3;
	int		m_bInput4;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSubDevicePage)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	int	m_nInput;

	// Generated message map functions
	//{{AFX_MSG(CSubDevicePage)
	virtual void OnOK();
	virtual void OnCancel();
	afx_msg void OnCheckField2();
	afx_msg void OnChkVideoInput1();
	afx_msg void OnChkVideoInput2();
	afx_msg void OnChkVideoInput3();
	afx_msg void OnChkVideoInput4();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	virtual bool SetId(int nId);
	virtual bool Apply();
	virtual bool Apply2();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SUBDEVICEPAGE_H__87D91257_CD40_45EF_9505_5D834F28CC15__INCLUDED_)
