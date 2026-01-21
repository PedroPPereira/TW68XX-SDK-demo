#pragma once
#include "Thread.h"
#include "VideoOut.h"

class CFk68 : public CThread
{
public:
	CFk68();
	virtual ~CFk68(void);

protected:
	virtual UINT Run();

	PBYTE m_buf;

public:
	static CVideoOut* m_vOut;
};
