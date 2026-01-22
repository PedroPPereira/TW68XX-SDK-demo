#if !defined(AFX_COPYTODLG_H__500AF243_1B9C_4D3E_8D5C_58F70FF9C458__INCLUDED_)
#define AFX_COPYTODLG_H__500AF243_1B9C_4D3E_8D5C_58F70FF9C458__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CopyToDlg.h : header file
//

#define MAX_COPYCHANNELS	32

/////////////////////////////////////////////////////////////////////////////
// CCopyToDlg dialog

class CCopyToDlg : public CDialog
{
// Construction
public:
	CCopyToDlg(CWnd* pParent = NULL);   // standard constructor
	CCopyToDlg(int nType, int nChannels, CWnd* pParent = NULL);

// Dialog Data
	//{{AFX_DATA(CCopyToDlg)
	enum { IDD = IDD_COPYTO_DIALOG };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCopyToDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CCopyToDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnChkChannelAll();
	afx_msg void OnChkChannel1();
	afx_msg void OnChkChannel2();
	afx_msg void OnChkChannel3();
	afx_msg void OnChkChannel4();
	afx_msg void OnChkChannel5();
	afx_msg void OnChkChannel6();
	afx_msg void OnChkChannel7();
	afx_msg void OnChkChannel8();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	bool m_CopyTo[MAX_COPYCHANNELS];
	int  m_nType;
	int	 m_nChannels;

	void SetType(int nType, int nChannels) { m_nType=nType; m_nChannels=nChannels; }
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COPYTODLG_H__500AF243_1B9C_4D3E_8D5C_58F70FF9C458__INCLUDED_)
