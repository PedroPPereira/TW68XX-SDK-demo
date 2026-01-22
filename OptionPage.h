//////////////////////////////////////////////////////////////////////////
// OptionPage.h  for class COptionPage
// created by liran, for TW68XX
//////////////////////////////////////////////////////////////////////////

#ifndef __OPTIONPAGE_H_
#define __OPTIONPAGE_H_

class COptionPage : public CDialog
{
public:
	COptionPage(UINT nIDTemplate, CWnd* pParentWnd = NULL) : CDialog(nIDTemplate, pParentWnd) {}
	virtual ~COptionPage() {}

	virtual bool SetId(int nId) = 0;
	virtual bool Apply() = 0;
	virtual bool Apply2() = 0;

protected:
	int m_nId;
};

#endif //__OPTIONPAGE_H_