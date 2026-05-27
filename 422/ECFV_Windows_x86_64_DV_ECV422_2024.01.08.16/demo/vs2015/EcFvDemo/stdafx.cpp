
// stdafx.cpp : 只包括标准包含文件的源文件
// EcFvDemo.pch 将作为预编译头
// stdafx.obj 将包含预编译类型信息

#include "stdafx.h"


BOOL IsFvDevOpen = FALSE;
HMODULE hDrv = NULL;
void * FvHandle = NULL;
PTcDoFeature TcDoFeature = NULL;
PTcDeleteHDL TcDeleteHDL = NULL;
PTcCreateHDL TcCreateHDL = NULL;
PTcWhereAreu TcWhereAreu = NULL;
PTcGetDevVsin TcGetDevVsin = NULL;
PTcChkPressed TcChkPressed = NULL;
PTcReadDevSn TcReadDevSn = NULL;
PTcCodeCnvrt TcCodeCnvrt = NULL;
PTcLoadFrBmp TcLoadFrBmp = NULL;

PTcDoTemplet TcDoTemplet = NULL;
PTcSafeMatch TcSafeMatch = NULL;
PTcGetImgDat TcGetImgDat = NULL;
PTcFeaFrmImg TcFeaFrmImg = NULL;
PTcTplFrmImg TcTplFrmImg = NULL;
PTcSaveAsBmp TcSaveAsBmp = NULL;
PTcExtnEntry TcExtnEntry = NULL;


int InitDrv(HMODULE hDrv)
{
	int nRet = -1;

	if (NULL == hDrv)
	{
		return -3;
	}

	TcCreateHDL = (PTcCreateHDL)GetProcAddress(hDrv, "TcCreateHDL");
	if (NULL == TcCreateHDL)
	{
		nRet = -1; goto TheEnd;
	}

	TcDeleteHDL = (PTcDeleteHDL)GetProcAddress(hDrv, "TcDeleteHDL");
	if (NULL == TcDeleteHDL)
	{
		nRet = -1; goto TheEnd;
	}

	TcWhereAreu = (PTcWhereAreu)GetProcAddress(hDrv, "TcWhereAreu");
	if (NULL == TcWhereAreu)
	{
		nRet = -1; goto TheEnd;
	}

	TcDoFeature = (PTcDoFeature)GetProcAddress(hDrv, "TcDoFeature");
	if (NULL == TcDoFeature)
	{
		nRet = -1; goto TheEnd;
	}


	TcGetDevVsin = (PTcGetDevVsin)GetProcAddress(hDrv, "TcGetDevVsin");
	if (NULL == TcGetDevVsin)
	{
		nRet = -1; goto TheEnd;
	}


	TcChkPressed = (PTcChkPressed)GetProcAddress(hDrv, "TcChkPressed");
	if (NULL == TcChkPressed)
	{
		nRet = -1; goto TheEnd;
	}


	TcReadDevSn = (PTcReadDevSn)GetProcAddress(hDrv, "TcReadDevSn");
	if (NULL == TcDoFeature)
	{
		nRet = -1; goto TheEnd;
	}

	TcDoTemplet = (PTcDoTemplet)GetProcAddress(hDrv, "TcDoTemplet");
	if (NULL == TcDoTemplet)
	{
		nRet = -1; goto TheEnd;
	}

	TcSafeMatch = (PTcSafeMatch)GetProcAddress(hDrv, "TcSafeMatch");
	if (NULL == TcSafeMatch)
	{
		nRet = -1; goto TheEnd;
	}

	TcGetImgDat = (PTcGetImgDat)GetProcAddress(hDrv, "TcGetImgDat");
	if (NULL == TcGetImgDat)
	{
		nRet = -1; goto TheEnd;
	}

	TcFeaFrmImg = (PTcFeaFrmImg)GetProcAddress(hDrv, "TcFeaFrmImg");
	if (NULL == TcFeaFrmImg)
	{
		nRet = -1; goto TheEnd;
	}

	TcTplFrmImg = (PTcTplFrmImg)GetProcAddress(hDrv, "TcTplFrmImg");
	if (NULL == TcTplFrmImg)
	{
		nRet = -1; goto TheEnd;
	}

	TcSaveAsBmp = (PTcSaveAsBmp)GetProcAddress(hDrv, "TcSaveAsBmp");
	if (NULL == TcSaveAsBmp)
	{
		nRet = -1; goto TheEnd;
	}

	TcExtnEntry = (PTcExtnEntry)GetProcAddress(hDrv, "TcExtnEntry");
	if (NULL == TcExtnEntry)
	{
		nRet = -1; goto TheEnd;
	}

	TcLoadFrBmp = (PTcLoadFrBmp)GetProcAddress(hDrv, "TcLoadFrBmp");
	if (NULL == TcLoadFrBmp)
	{
		nRet = -1; goto TheEnd;
	}
	
	TcCodeCnvrt = (PTcCodeCnvrt)GetProcAddress(hDrv, "TcCodeCnvrt");
	if (NULL == TcCodeCnvrt)
	{
		nRet = -1; goto TheEnd;
	}

	nRet = 0;
TheEnd:

	return nRet;
}



/* 加载指定长度的二进制数据，返回实际加载量 */
int LoadBinFile(const char *chFile, void *pBin, int nSiz)
{
	FILE *fp;
	if (!chFile || !chFile[0]) return (0);
	if (!pBin || nSiz <= 0) return (0);

	fp = fopen(chFile, "rb");
	if (!fp) return (0);

	nSiz = (int)fread(pBin, 1, nSiz, fp);

	fclose(fp); return (nSiz);
}

/* 保存指定长度的二进制数据，返回实际保存量 */
int SaveBinFile(const char *chFile, const void *pBin, int nSiz, int nAdd/* = 0*/)
{
	FILE *fp;
	if (!chFile || !chFile[0]) return (0);
	if (!pBin || nSiz <= 0) return (0);

	fp = fopen(chFile, nAdd ? "ab" : "wb");
	if (!fp) return (0);

	nSiz = (int)fwrite(pBin, 1, nSiz, fp);
	fflush(fp);
	fclose(fp); return (nSiz);
}