
// stdafx.h : 标准系统包含文件的包含文件，
// 或是经常使用但不常更改的
// 特定于项目的包含文件

#pragma once

#ifndef VC_EXTRALEAN
#define VC_EXTRALEAN            // 从 Windows 头中排除极少使用的资料
#endif

#include "targetver.h"

#define _ATL_CSTRING_EXPLICIT_CONSTRUCTORS      // 某些 CString 构造函数将是显式的

// 关闭 MFC 对某些常见但经常可放心忽略的警告消息的隐藏
#define _AFX_ALL_WARNINGS

#include <afxwin.h>         // MFC 核心组件和标准组件
#include <afxext.h>         // MFC 扩展


#include <afxdisp.h>        // MFC 自动化类



#ifndef _AFX_NO_OLE_SUPPORT
#include <afxdtctl.h>           // MFC 对 Internet Explorer 4 公共控件的支持
#endif
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>             // MFC 对 Windows 公共控件的支持
#endif // _AFX_NO_AFXCMN_SUPPORT

#include <afxcontrolbars.h>     // 功能区和控件条的 MFC 支持

enum FUN_DIX {	FV_GET_REG = 0,
				FV_GET_VER, 
				FV_MATCH, 
				FV_GET_REG_IMG, 
				FV_GET_VER_IMG, 
				FV_GET_REG_SAVE_IMG,
				FV_GET_VER_SAVE_IMG,
				EC_GET_DEVSN,
				EC_FIND_DEV,EC_GET_FW,
				EC_GET_FP_STATUS,
				EC_FRM_IMG_REG_MUT,
				EC_FRM_IMG_VER_MUT,
				EC_SET_CANCEL
};

#define EC_SET_CANECL		51
#define FORMAT_BIN			0
#define FORMAT_BASE64		1
#define EC_FV_MUT_SIZE		(1024 * 50)
#define EC_MALLOC_SIZE		(1024 * 1024)
#define EC_SUCC				1
#define STD_API				__stdcall

typedef int  (STD_API * PTcDoFeature)(void *vHdl, void *hFea);
typedef int  (STD_API * PTcDeleteHDL)(void * vHdl);
typedef void *  (STD_API * PTcCreateHDL)(int nPort, int nProt, int nRidx, int nSped);
typedef int  (STD_API * PTcWhereAreu)(int nBgn, int nEnd, int nRidx, int nMask, const char *chFix);
typedef int  (STD_API * PTcGetDevVsin)(void *vHdl, char *pszDevVsin);
typedef int  (STD_API * PTcChkPressed)(void *vHdl, int *nFrtSts, int *nBckSts);
typedef int  (STD_API * PTcReadDevSn)(void *vHdl, char *chSn);
typedef int  (STD_API * PTcDoTemplet)(void *vHdl, char *hTpl);
typedef int  (STD_API * PTcSafeMatch)(void *vHdl, const char *hFea, const char *hTpl, int nLvl);
typedef int  (STD_API * PTcGetImgDat)(void *vHdl, int nIdx, void *hFpr);
typedef int  (STD_API * PTcFeaFrmImg)(void *vHdl, const char *hFpr, char *hFea);
typedef int  (STD_API * PTcTplFrmImg)(void *vHdl, const char *hFp0, const char *hFp1, const char *hFp2, const char *hFp3, char *hTpl);
typedef int  (STD_API * PTcSaveAsBmp)(const char *chFile, const char *hFpr);
typedef int  (STD_API * PTcExtnEntry)(void *vHdl, int nRead, int nIdx, int nVal, void *hVoid);
typedef int  (STD_API * PTcCodeCnvrt)(int bEnc, int nFmt, void *hDst, const void *hSrc, int nLen);
typedef int  (STD_API * PTcLoadFrBmp)(const char *chFile, void *hFpr, int nStyle);

extern BOOL IsFvDevOpen;
extern HMODULE hDrv;
extern void * FvHandle;
extern PTcDoFeature TcDoFeature;
extern PTcDeleteHDL TcDeleteHDL;
extern PTcCreateHDL TcCreateHDL;
extern PTcWhereAreu TcWhereAreu;
extern PTcGetDevVsin TcGetDevVsin;
extern PTcChkPressed TcChkPressed;
extern PTcReadDevSn TcReadDevSn;
extern PTcCodeCnvrt TcCodeCnvrt;
extern PTcLoadFrBmp TcLoadFrBmp;

extern PTcDoTemplet TcDoTemplet;
extern PTcSafeMatch TcSafeMatch;
extern PTcGetImgDat TcGetImgDat;
extern PTcFeaFrmImg TcFeaFrmImg;
extern PTcTplFrmImg TcTplFrmImg;
extern PTcSaveAsBmp TcSaveAsBmp;
extern PTcExtnEntry TcExtnEntry;

extern int InitDrv(HMODULE hDrv);

#ifndef TCY_SUCC
#define IsWell(r)				((r) >= 0)			/* 是否OK啦 */

#define TCY_SUCC				0					/* 成功操作 */
#define TCY_FAIL				-1					/* 失败结果 */
#define TCY_ERRO				-2					/* 校验错误 */
#define TCY_PARA				-3					/* 参数错误 */
#define TCY_EMPT				-4					/* 空特征库 */
#define TCY_NOFP				-5					/* 未按或孬 */
#define TCY_NSAM				-6					/* 值不相关 */
#define TCY_NMAT				-7					/* 值不匹配 */
#define TCY_NMEM				-8					/* 内存不足 */
#define TCY_FLSH				-9					/* 有闪存错 */
#define TCY_NODV				-10					/* 传感器错 */
#define TCY_TOLV				-11					/* 请抬起手 */
#define TCY_NSUP				-12					/* 不支持令 */
#define TCY_TMOT				-13					/* 操作超时 */
#define TCY_BUSY				-14					/* 我很忙啊 */
#define TCY_NLNK				-15					/* 设备断开 */
#define TCY_LESS				-16					/* 特点过少 */
#define TCY_CNCL				-17					/* 取消操作 */
#define TCY_FILE				-18					/* 文件错误 */
 
#endif /* #ifndef TCY_SUCC */

/* 加载指定长度的二进制数据，返回实际加载量 */
extern int LoadBinFile(const char *chFile, void *pBin, int nSiz);

/* 保存指定长度的二进制数据，返回实际保存量 */
extern int SaveBinFile(const char *chFile, const void *pBin, int nSiz, int nAdd/* = 0*/);

#ifdef _UNICODE
#if defined _M_IX86
#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='x86' publicKeyToken='6595b64144ccf1df' language='*'\"")
#elif defined _M_X64
#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='amd64' publicKeyToken='6595b64144ccf1df' language='*'\"")
#else
#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")
#endif
#endif


