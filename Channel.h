#pragma once
#include "videownd.h"
#include "Thread.h"
#include "Surface.h"
#include "VideoOut.h"
#include "PlayWave.h"
#include "AviWriter.h"
#include "Dinterlace.h"

class CChannel : public CVideoWnd, public CSurface, public CAviWriter, public CThread
{
public:
	CChannel();
	virtual ~CChannel(void);

	bool   Open(int width, int height, int pxlFormat=1, bool bY41P=FALSE, bool bDeinterlace=FALSE);
	void   Close();
	bool   OnVideoStream(VOID *DataBuf, int width, int height, __int64 pts, PVOID ctx);
	bool   OnAudioStream(VOID *DataBuf, LONG Length, __int64 pts);
	void   ShowVideo(bool bShow);
	void   EnableSound(bool bEnable) { m_bSound=bEnable; }
	void   EnableDeinterlace(bool bEnable);
	void   UpdateStatus();
	bool   Save(bool bSave, ULONG nFrameRate=25);
	bool   IsSaving() { return m_bSaving; }
	void   Snap();
	void   CheckSignal();

	virtual bool IsVisible(){ return m_bVisible;}

	static CVideoOut* InitRender();
	static void UninitRender();
	static void InitSound();
	static void UninitSound();

	typedef struct tagFrameData {
		PVOID	pData;
		int		nLen;
		__int64 pts;
	}TFrameData, *PFrameData;

protected:
	virtual void OnSetCurrent();
	virtual UINT Run();

protected:
	bool   m_bSound;
	bool   m_bSaving;
	ULONG  m_vDuration;
	int	   m_nSnap;
	PBYTE  m_bufTemp[2];
	int    m_nPixelFormat;
	bool   m_bSignal;
	bool   m_bDeinterlace;

	TFrameData	m_vFrameData;
	TFrameData	m_aFrameData;
	CDinterlace	m_di;

	static CVideoOut m_vOut;
	static CPlayWave m_aOut;
};
