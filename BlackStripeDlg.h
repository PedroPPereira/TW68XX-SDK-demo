#if !defined(AFX_BLACKSTRIPEDLG_H__7AF45D05_2BCB_41C3_A932_2911C4AB40BB__INCLUDED_)
#define AFX_BLACKSTRIPEDLG_H__7AF45D05_2BCB_41C3_A932_2911C4AB40BB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// BlackStripeDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CBlackStripeDlg dialog

class CBlackStripeDlg : public CDialog
{
// Construction
public:
	CBlackStripeDlg(CWnd* pParent = NULL);   // standard constructor

	void Init(HMODULE hSdk, int nId) {m_hSdk=hSdk; m_nId=nId;}

// Dialog Data
	//{{AFX_DATA(CBlackStripeDlg)
	enum { IDD = IDD_BLACKSTRIPE };
	int		m_nId;
	int		m_nVleft;
	int		m_nVright;
	//}}AFX_DATA

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CBlackStripeDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HMODULE m_hSdk;

	// Generated message map functions
	//{{AFX_MSG(CBlackStripeDlg)
	afx_msg void OnSelchangeComboChannel();
	afx_msg void OnSelchangeComboVleft();
	afx_msg void OnSelchangeComboVright();
	afx_msg void OnBtnDelayDefault();
	afx_msg void OnBtnStripeDefault();
	afx_msg void OnBtnAll();
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnLeft();
	afx_msg void OnBtnRight();
	afx_msg void OnBtnUp();
	afx_msg void OnBtnDown();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_BLACKSTRIPEDLG_H__7AF45D05_2BCB_41C3_A932_2911C4AB40BB__INCLUDED_)
