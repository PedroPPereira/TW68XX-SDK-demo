// CopyToDlg.cpp : implementation file
//

#include "stdafx.h"
#include "tw68xx.h"
#include "CopyToDlg.h"
#include "OptionDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCopyToDlg dialog


CCopyToDlg::CCopyToDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CCopyToDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CCopyToDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	ZeroMemory(m_CopyTo, sizeof(m_CopyTo));
	m_nType = ITEM_CHANNEL;
}

CCopyToDlg::CCopyToDlg(int nType, int nChannels, CWnd* pParent /*=NULL*/)
: CDialog(CCopyToDlg::IDD, pParent),
m_nType(nType),m_nChannels(nChannels)
{
	//{{AFX_DATA_INIT(CCopyToDlg)
	// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	ZeroMemory(m_CopyTo, sizeof(m_CopyTo));
}

void CCopyToDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCopyToDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CCopyToDlg, CDialog)
	//{{AFX_MSG_MAP(CCopyToDlg)
	ON_BN_CLICKED(IDC_CHK_CHANNEL_ALL, OnChkChannelAll)
	ON_BN_CLICKED(IDC_CHK_CHANNEL1, OnChkChannel1)
	ON_BN_CLICKED(IDC_CHK_CHANNEL2, OnChkChannel2)
	ON_BN_CLICKED(IDC_CHK_CHANNEL3, OnChkChannel3)
	ON_BN_CLICKED(IDC_CHK_CHANNEL4, OnChkChannel4)
	ON_BN_CLICKED(IDC_CHK_CHANNEL5, OnChkChannel5)
	ON_BN_CLICKED(IDC_CHK_CHANNEL6, OnChkChannel6)
	ON_BN_CLICKED(IDC_CHK_CHANNEL7, OnChkChannel7)
	ON_BN_CLICKED(IDC_CHK_CHANNEL8, OnChkChannel8)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCopyToDlg message handlers

void CCopyToDlg::OnChkChannelAll()
{
	bool bAll = ((CButton*)GetDlgItem(IDC_CHK_CHANNEL_ALL))->GetCheck();
	int  i;
	for(i=0; i<min(m_nChannels,MAX_COPYCHANNELS); i++) {
		m_CopyTo[i] = bAll;
		((CButton*)GetDlgItem(IDC_CHK_CHANNEL1+i))->SetCheck(bAll);
	}
}

void CCopyToDlg::OnChkChannel1()
{
	ULONG nChannel = 0;
	m_CopyTo[nChannel] = ((CButton*)GetDlgItem(IDC_CHK_CHANNEL1+nChannel))->GetCheck();
	if(!m_CopyTo[nChannel]) {
		((CButton*)GetDlgItem(IDC_CHK_CHANNEL_ALL))->SetCheck(FALSE);
	}
	else {
		int i;
		for(i=0; i<min(m_nChannels,MAX_COPYCHANNELS); i++) {
			if(!m_CopyTo[i]) break;
		}
		if(i >= m_nChannels) ((CButton*)GetDlgItem(IDC_CHK_CHANNEL_ALL))->SetCheck(TRUE);
	}
}

void CCopyToDlg::OnChkChannel2()
{
	ULONG nChannel = 1;
	m_CopyTo[nChannel] = ((CButton*)GetDlgItem(IDC_CHK_CHANNEL1+nChannel))->GetCheck();
	if(!m_CopyTo[nChannel]) {
		((CButton*)GetDlgItem(IDC_CHK_CHANNEL_ALL))->SetCheck(FALSE);
	}
	else {
		int i;
		for(i=0; i<min(m_nChannels,MAX_COPYCHANNELS); i++) {
			if(!m_CopyTo[i]) break;
		}
		if(i >= m_nChannels) ((CButton*)GetDlgItem(IDC_CHK_CHANNEL_ALL))->SetCheck(TRUE);
	}
}

void CCopyToDlg::OnChkChannel3()
{
	ULONG nChannel = 2;
	m_CopyTo[nChannel] = ((CButton*)GetDlgItem(IDC_CHK_CHANNEL1+nChannel))->GetCheck();
	if(!m_CopyTo[nChannel]) {
		((CButton*)GetDlgItem(IDC_CHK_CHANNEL_ALL))->SetCheck(FALSE);
	}
	else {
		int i;
		for(i=0; i<min(m_nChannels,MAX_COPYCHANNELS); i++) {
			if(!m_CopyTo[i]) break;
		}
		if(i >= m_nChannels) ((CButton*)GetDlgItem(IDC_CHK_CHANNEL_ALL))->SetCheck(TRUE);
	}
}

void CCopyToDlg::OnChkChannel4()
{
	ULONG nChannel = 3;
	m_CopyTo[nChannel] = ((CButton*)GetDlgItem(IDC_CHK_CHANNEL1+nChannel))->GetCheck();
	if(!m_CopyTo[nChannel]) {
		((CButton*)GetDlgItem(IDC_CHK_CHANNEL_ALL))->SetCheck(FALSE);
	}
	else {
		int i;
		for(i=0; i<min(m_nChannels,MAX_COPYCHANNELS); i++) {
			if(!m_CopyTo[i]) break;
		}
		if(i >= m_nChannels) ((CButton*)GetDlgItem(IDC_CHK_CHANNEL_ALL))->SetCheck(TRUE);
	}
}

void CCopyToDlg::OnChkChannel5()
{
	ULONG nChannel = 4;
	m_CopyTo[nChannel] = ((CButton*)GetDlgItem(IDC_CHK_CHANNEL1+nChannel))->GetCheck();
	if(!m_CopyTo[nChannel]) {
		((CButton*)GetDlgItem(IDC_CHK_CHANNEL_ALL))->SetCheck(FALSE);
	}
	else {
		int i;
		for(i=0; i<min(m_nChannels,MAX_COPYCHANNELS); i++) {
			if(!m_CopyTo[i]) break;
		}
		if(i >= m_nChannels) ((CButton*)GetDlgItem(IDC_CHK_CHANNEL_ALL))->SetCheck(TRUE);
	}
}

void CCopyToDlg::OnChkChannel6()
{
	ULONG nChannel = 5;
	m_CopyTo[nChannel] = ((CButton*)GetDlgItem(IDC_CHK_CHANNEL1+nChannel))->GetCheck();
	if(!m_CopyTo[nChannel]) {
		((CButton*)GetDlgItem(IDC_CHK_CHANNEL_ALL))->SetCheck(FALSE);
	}
	else {
		int i;
		for(i=0; i<min(m_nChannels,MAX_COPYCHANNELS); i++) {
			if(!m_CopyTo[i]) break;
		}
		if(i >= m_nChannels) ((CButton*)GetDlgItem(IDC_CHK_CHANNEL_ALL))->SetCheck(TRUE);
	}
}

void CCopyToDlg::OnChkChannel7()
{
	ULONG nChannel = 6;
	m_CopyTo[nChannel] = ((CButton*)GetDlgItem(IDC_CHK_CHANNEL1+nChannel))->GetCheck();
	if(!m_CopyTo[nChannel]) {
		((CButton*)GetDlgItem(IDC_CHK_CHANNEL_ALL))->SetCheck(FALSE);
	}
	else {
		int i;
		for(i=0; i<min(m_nChannels,MAX_COPYCHANNELS); i++) {
			if(!m_CopyTo[i]) break;
		}
		if(i >= m_nChannels) ((CButton*)GetDlgItem(IDC_CHK_CHANNEL_ALL))->SetCheck(TRUE);
	}
}

void CCopyToDlg::OnChkChannel8()
{
	ULONG nChannel = 7;
	m_CopyTo[nChannel] = ((CButton*)GetDlgItem(IDC_CHK_CHANNEL1+nChannel))->GetCheck();
	if(!m_CopyTo[nChannel]) {
		((CButton*)GetDlgItem(IDC_CHK_CHANNEL_ALL))->SetCheck(FALSE);
	}
	else {
		int i;
		for(i=0; i<min(m_nChannels,MAX_COPYCHANNELS); i++) {
			if(!m_CopyTo[i]) break;
		}
		if(i >= m_nChannels) ((CButton*)GetDlgItem(IDC_CHK_CHANNEL_ALL))->SetCheck(TRUE);
	}
}

BOOL CCopyToDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	CString strText;
	int 	i;
	UINT	uStrID = (m_nType == ITEM_CHANNEL) ? IDS_CHANNEL_ID : IDS_SUBDEVICE_ID;

	for(i=IDC_CHK_CHANNEL1; i<IDC_CHK_CHANNEL_ALL; i++) {
		strText.Format(uStrID, i-IDC_CHK_CHANNEL1+1);
		SetDlgItemText(i, strText);
	}

	for(i=0; i<min(m_nChannels,MAX_COPYCHANNELS); i++) {
		((CButton*)GetDlgItem(IDC_CHK_CHANNEL1+i))->SetCheck(m_CopyTo[i]);
	}

	for(i=m_nChannels; i<MAX_COPYCHANNELS; i++) {
		GetDlgItem(IDC_CHK_CHANNEL1+i)->EnableWindow(FALSE);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
