/**
 ***************************************************************************************
 *  Copyright (C) 2008, Sharebit
 *  All rights reserved.
 *
 *  @file 		AviWriter.cpp
 *  @brief		写AVI文件的类CAviWriter实现
 *
 *  @version	0.1
 *  @author		liran
 *	@brief		created
 *  @date		2008/03/06
 ***************************************************************************************
 */

#include "stdafx.h"
#include <windows.h>
#include "ScopedLock.h"
#include "AviWriter.h"

#pragma comment(lib, "vfw32.lib")

int CAviWriter::m_iAviRef = 0;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

/** 
 ***************************************************************************************
 *  构造函数
 ***************************************************************************************
 */
CAviWriter::CAviWriter() :
m_pAviFile(NULL),
m_pStreamV(NULL),m_pStreamA(NULL),
m_iFrameRate(25),m_bKeyFramed(FALSE),
m_iLastPts(0),m_iLastPtsV(0),
m_iFramesCnt(0),m_iLength(0)
{
	ZeroMemory(m_szFileName, MAX_PATH*sizeof(TCHAR));
	if(m_iAviRef==0) {
		AVIFileInit();
	}
	m_iAviRef++;
}

/** 
 ***************************************************************************************
 *  析构函数
 ***************************************************************************************
 */
CAviWriter::~CAviWriter()
{
	Close();
	m_iAviRef--;
	if(m_iAviRef<=0) {
		AVIFileExit();
		m_iAviRef=0;
	}
}

/** 
 ***************************************************************************************
 *  打开文件
 *  @param[in] szFileName 文件名
 *  @param[in] vsi 视频流信息，如果为NULL表示没有视频流
 *  @param[in] asi 音频流信息，如果为NULL表示没有音频流
 *  @return 成功返回TRUE，否则FALSE
 *
 *  @pre \e szFileName变量必须是有效的路径+文件名，不能为NULL
 *  @note 文件打开成功后，不用时需要Close
 *  @see ::WriteVideo ::WriteAudio ::Close
 ***************************************************************************************
 */
BOOL CAviWriter::Open(LPCTSTR szFileName, PVideoStreamInfo vsi, PAudioStreamInfo asi)
{
	CrScopedLock autoLock(&m_csWrite);

	if(!Open(szFileName)) {
		return FALSE;
	}

	if((vsi!=NULL) && !CreateVideoStream(vsi->width, vsi->height, vsi->frame_rate, vsi->fccHandler)) {
		return FALSE;
	}
	
	if((asi!=NULL) && !CreateAudioStream(asi->wfx, asi->sample_size, asi->fccHandler)) {
		return FALSE;
	}

	return TRUE;
}

/** 
 ***************************************************************************************
 *  打开文件
 *  @param[in] szFileName 文件名
 *  @return 成功返回TRUE，否则FALSE
 *
 *  @pre \e szFileName变量必须是有效的路径+文件名，不能为NULL
 *  @note 文件打开成功后，不用时需要Close
 *  @see ::WriteVideo ::WriteAudio ::Close
 ***************************************************************************************
 */
inline BOOL CAviWriter::Open(LPCTSTR szFileName)
{
	if(m_pAviFile != NULL) {
		return FALSE;
	}
	
	m_iLastPtsV = 0;
	m_iSamplesA= m_iSamplesV = 0;
	m_pStreamA = m_pStreamV  =NULL;
	m_iLength  = m_iFramesCnt= 0;
	m_bKeyFramed = FALSE;
	
	/*同步变量初始化结束*/
	ZeroMemory(m_szFileName, MAX_PATH*sizeof(TCHAR));
	lstrcpy(m_szFileName, szFileName);
	
	return (AVIFileOpen(&m_pAviFile, szFileName, OF_CREATE|OF_WRITE|OF_SHARE_DENY_WRITE, NULL)==0);
}

/** 
 ***************************************************************************************
 *  关闭文件
 *
 *  @see ::WriteVideo ::WriteAudio ::Open
 ***************************************************************************************
 */
VOID CAviWriter::Close()
{
	CrScopedLock autoLock(&m_csWrite);
	
	if(m_pStreamV) {
		AVIStreamRelease(m_pStreamV);
		m_pStreamV = NULL;
	}
	if(m_pStreamA) {
		AVIStreamRelease(m_pStreamA);
		m_pStreamA = NULL;
	}
	if(m_pAviFile) {
		AVIFileRelease(m_pAviFile);
		m_pAviFile = NULL;
	}
}

/** 
 ***************************************************************************************
 *  创建视频流
 *  @param[in] dwWidth视频图像宽度
 *  @param[in] dwHeight视频图像高度
 *  @param[in] dwFrmRate视频图像帧率
 *  @param[in] fccHandler视频编码器FOURCC
 *  @return 成功返回TRUE，否则FALSE
 *
 *  @pre \e 文件打开成功后才能调用该函数
 *  @see ::Open ::CreateAudioStream ::WriteVideo ::WriteAudio ::Close
 ***************************************************************************************
 */
inline BOOL CAviWriter::CreateVideoStream(ULONG dwWidth, ULONG dwHeight, ULONG dwFrmRate, ULONG fccHandler)
{
	if((m_pAviFile==NULL) || (m_pStreamV!=NULL)) {
		return FALSE;
	}
	if(dwFrmRate != 0) m_iFrameRate=dwFrmRate;
	
	AVISTREAMINFO aviStreamInfo;	/*AVIStreamHeader aviStreamInfo;*/
	BITMAPINFOHEADER bmiHeader;
	ZeroMemory(&aviStreamInfo,sizeof(AVISTREAMINFO));
	ZeroMemory(&bmiHeader,sizeof(BITMAPINFOHEADER));
	
	aviStreamInfo.fccType				= streamtypeVIDEO;//mmioFOURCC('v','i','d','s');
	aviStreamInfo.fccHandler			= fccHandler;
	aviStreamInfo.dwRate				= m_iFrameRate;
	aviStreamInfo.dwScale				= 1;
	aviStreamInfo.dwSuggestedBufferSize = (dwWidth*dwHeight*2);
	aviStreamInfo.rcFrame.left			= 0;
	aviStreamInfo.rcFrame.top			= 0;
	aviStreamInfo.rcFrame.right			= dwWidth;
	aviStreamInfo.rcFrame.bottom		= dwHeight;
	aviStreamInfo.dwQuality				= -1;
	
	if(AVIFileCreateStream(m_pAviFile, &m_pStreamV, &aviStreamInfo) != 0) {
		return FALSE;
	}

	bmiHeader.biSize		= sizeof(BITMAPINFOHEADER);
	bmiHeader.biCompression = fccHandler;
	bmiHeader.biWidth		= dwWidth;
	bmiHeader.biHeight		= dwHeight;
	bmiHeader.biBitCount	= 16;
	bmiHeader.biPlanes		= 1;
	bmiHeader.biSizeImage	= dwWidth * dwHeight * (bmiHeader.biBitCount/8);
	if(AVIStreamSetFormat(m_pStreamV, 0, &bmiHeader, bmiHeader.biSize) != 0) {
		AVIStreamRelease(m_pStreamV);
		m_pStreamV = NULL;
		return FALSE;
	}
	
	return TRUE;
}

/** 
 ***************************************************************************************
 *  创建音频流
 *  @param[in] wfx音频流格式
 *  @param[in] nSampleSize一个音频包大小
 *  @param[in] fccHandler音频编码器FOURCC
 *  @return 成功返回TRUE，否则FALSE
 *
 *  @pre \e 文件打开成功后才能调用该函数
 *  @see ::Open ::CreateVideoStream ::WriteVideo ::WriteAudio ::Close
 ***************************************************************************************
 */
inline BOOL CAviWriter::CreateAudioStream(WAVEFORMATEX wfx, ULONG nSampleSize, ULONG fccHandler)
{
	if((m_pAviFile==NULL) || (m_pStreamA!=NULL)) {
		return FALSE;
	}
	
	AVISTREAMINFO aviStreamInfo;	/*AVIStreamHeader aviStreamInfo;*/
	
	ZeroMemory(&aviStreamInfo,sizeof(AVISTREAMINFO));
	aviStreamInfo.fccType		= streamtypeAUDIO;
	aviStreamInfo.fccHandler	= fccHandler;
	aviStreamInfo.dwQuality		= 0;
	aviStreamInfo.dwRate		= wfx.nAvgBytesPerSec;
	aviStreamInfo.dwScale		= wfx.nBlockAlign;
	aviStreamInfo.dwSampleSize	= nSampleSize;
	if(AVIFileCreateStream(m_pAviFile, &m_pStreamA, &aviStreamInfo) != 0) {
		return FALSE;
	}

	if(wfx.wFormatTag==WAVE_FORMAT_IMA_ADPCM) {
 		IMAADPCMWAVEFORMAT adpcmHeader;
		adpcmHeader.wfx = wfx;
		adpcmHeader.wSamplesPerBlock = (WORD)((wfx.nAvgBytesPerSec / 4) / (WORD)nSampleSize);
		if(AVIStreamSetFormat(m_pStreamA, 0, &adpcmHeader, sizeof(IMAADPCMWAVEFORMAT)) != 0) {
			AVIStreamRelease(m_pStreamA);
			m_pStreamA = NULL;
		}
	}
	else {
		if(AVIStreamSetFormat(m_pStreamA, 0, &wfx, sizeof(WAVEFORMATEX)) != 0) {
			AVIStreamRelease(m_pStreamA);
			m_pStreamA = NULL;
		}
	}
	
	return TRUE;	
}

/** 
 ***************************************************************************************
 *  写视频帧到文件
 *  @param[in] pData指向视频图像数据缓冲的指针
 *  @param[in] dwSize图像数据大小
 *  @param[in] isKeyFrm是否是关键帧(I帧)
 *  @param[in] pts当前帧的时间戳，用于同步
 *  @param[in] duration当前帧时间长度
 *  @return 成功返回dwSize，否则返回0 -- 文件在等待I帧，但此帧不是I帧；
 *          返回-1 -- 视频流未创建；返回-2 -- 写空白帧到文件失败；
 *			返回-3 -- 写帧数据到文件失败
 *
 *  @pre \e 创建视频流成功后才可调用该函数
 *  @see ::CreateVideoStream ::WriteAudio
 ***************************************************************************************
 */
LONG CAviWriter::WriteVideo(BYTE *pData, ULONG dwSize, ULONGLONG pts, ULONG duration)
{
	CrScopedLock autoLock(&m_csWrite);

	if(m_pStreamV == NULL) {
		return -1;
	}

	if(!m_bKeyFramed) {
		m_bKeyFramed = TRUE;
		m_iLastPts = m_iLastPtsV = pts;
	}

//	if(pts <= m_iLastPts) {
		//如果出现这种情况，会导致添加过多的空帧
//		return -4;
//	}

	//当文件帧率设置为全帧率时，根据时间戳决定中间要不要加上空的视频帧
	ULONG iDiff = (ULONG)(pts - m_iLastPts);
	ULONG iEmpty, iSamples=m_iSamplesV;
	ULONG iSecDiff = (ULONG)(pts - m_iLastPtsV);
		
	duration = (duration-1) * 10000;	//换算为百纳秒,允许的误差范围为1ms
	iEmpty = iDiff / duration;
	if(iEmpty > 1) {
		m_iFramesCnt += iEmpty-1;
	}
	if(iSecDiff >= 10000000) {
		//时间计数已经到一秒
		if(m_iFramesCnt < m_iFrameRate) {
			//不足全帧率时补上一个空帧
			iEmpty += m_iFrameRate - m_iFramesCnt;
		}
		iDiff = iSecDiff % 10000000;
		if(iDiff >= duration) {
			iEmpty += iDiff / duration;
			if(iEmpty > 10) {
				//防止加入过多
				iEmpty = min(iEmpty, m_iFrameRate);
			}
		}
		m_iFramesCnt= 0;
		m_iLastPtsV+= iSecDiff;
	}
	if(iEmpty>1) {
		//这个地方添加太多的话，很可能导致AVIFileRelease函数调用很慢，几秒钟都可能
		//但不添加的话，帧率不实时的时候Play sdk得到的时间长度与实际长度不一致，导致搜索不准确
		//应该尽量想办法不要写空帧到avi文件，可能更改播放程序可以达到目的
		for(iDiff=1; iDiff<iEmpty; iDiff++) {
			if(AVIStreamWrite(m_pStreamV, m_iSamplesV++, 1, pData, 0, 0, NULL, NULL)) {
				return -2;
			}
		}
	}

	if(AVIStreamWrite(m_pStreamV, m_iSamplesV++, 1,	pData, dwSize, AVIIF_KEYFRAME,	NULL, NULL)!=0) {
		return -3;
	}
	m_iLastPts = pts;
	m_iFramesCnt++;
	m_iLength += dwSize;

	return dwSize;
}

/** 
 ***************************************************************************************
 *  写音频包到文件
 *  @param[in] pData指向音频数据缓冲的指针
 *  @param[in] dwSize数据大小
 *  @param[in] pts当前包的时间戳，用于同步
 *  @param[in] duration当前包时间长度
 *  @return 成功返回dwSize，否则
 *          返回-1 -- 音频流未创建；返回-3 -- 写数据到文件失败；
 *
 *  @pre \e 创建音频流成功后才可调用该函数
 *  @see ::CreateAudioStream ::WriteVideo
 ***************************************************************************************
 */
LONG CAviWriter::WriteAudio(BYTE *pData, ULONG dwSize)
{
	CrScopedLock autoLock(&m_csWrite);

	if(m_pStreamA == NULL) {
		return -1;
	}

	if(AVIStreamWrite(m_pStreamA, m_iSamplesA++, 1,	pData, dwSize, AVIIF_KEYFRAME,	NULL, NULL)!=0) {
		return -3;
	}

	m_iLength += dwSize;

	return dwSize;
}

/** 
 ***************************************************************************************
 *  获取文件当前大小
 *  @return 成功当前文件大小，失败返回-1
 *
 *  @pre \e 打开文件后才可调用该函数
 *  @see ::Open
 ***************************************************************************************
 */
LONG CAviWriter::GetSize()
{
	if(m_pAviFile == NULL) {
		return -1;
	}

	return m_iLength;
}
