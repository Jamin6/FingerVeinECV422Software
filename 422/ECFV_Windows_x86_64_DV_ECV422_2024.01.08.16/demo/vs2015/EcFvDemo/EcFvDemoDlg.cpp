
// EcFvDemoDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "EcFvDemo.h"
#include "EcFvDemoDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 用于应用程序“关于”菜单项的 CAboutDlg 对话框

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

// 实现
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CEcFvDemoDlg 对话框



CEcFvDemoDlg::CEcFvDemoDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_ECFVDEMO_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	IsFvDevOpen = FALSE;

#if _WIN64
	const char * PathName = "libEcFvDev_x64.dll";
#else
	const char * PathName = "libEcFvDev_x32.dll";
#endif
	int nRet = -1;
	CString str = "";

	/*---加载动态库---*/
	hDrv = LoadLibrary(PathName);
	if (NULL == hDrv)
	{
		str.Format("加载动态库[%s]失败.错误码[%d]\n", __FILE__, __LINE__, PathName, GetLastError());
		MessageBox(str, "提示信息", MB_OK | MB_ICONERROR);
		exit(0);
	}

	if ((nRet = InitDrv(hDrv)) < 0)
	{
		str.Format("初始化动态库[%s]失败.错误码[%d]\n", __FILE__, __LINE__, PathName, GetLastError());
		MessageBox(str, "提示信息", MB_OK | MB_ICONERROR);
		exit(0);
	}

	/*---初始化打开设备---*/
	if ((nRet = EcOpenFvDev()) < 0) 
	{
		MessageBox("初始化环境失败/设备断开请插入指静脉设备/无授权", "提示信息", MB_OK | MB_ICONERROR);
		IsFvDevOpen = FALSE;
	}
	else {
		IsFvDevOpen = TRUE;
	}
 
}


CEcFvDemoDlg::~CEcFvDemoDlg() 
{
	if (NULL != FvHandle) { TcDeleteHDL(FvHandle); FvHandle = NULL; }
	if (NULL != hDrv){ FreeLibrary(hDrv); hDrv = NULL; }
	IsFvDevOpen = FALSE;
}

void CEcFvDemoDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO1, m_conn);
	DDX_Control(pDX, IDC_CMB_TIMEOUT, m_timeout);
	DDX_Control(pDX, IDC_CHK_REGSHOW, m_check_regshowdlg);
	DDX_Control(pDX, IDC_CHK_VERSHOW, m_check_vershowdlg);
	DDX_Control(pDX, IDC_CHK_SM4, m_is_sm4);
	DDX_Control(pDX, IDC_CMB_MATCH_LEVEL, m_match_level);
}

BEGIN_MESSAGE_MAP(CEcFvDemoDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BTN_REG, &CEcFvDemoDlg::OnBnClickedBtnReg)
	ON_BN_CLICKED(IDC_BTN_VER, &CEcFvDemoDlg::OnBnClickedBtnVer)
	ON_BN_CLICKED(IDC_BTN_MATCH, &CEcFvDemoDlg::OnBnClickedBtnMatch)
	ON_BN_CLICKED(IDC_BTN_SAVE_REG_IMG, &CEcFvDemoDlg::OnBnClickedBtnSaveRegImg)
	ON_BN_CLICKED(IDC_BTN_SAVE_VER_IMG, &CEcFvDemoDlg::OnBnClickedBtnSaveVerImg)
	ON_BN_CLICKED(IDC_BTN_FIND_DEV, &CEcFvDemoDlg::OnBnClickedBtnFindDev)
	ON_BN_CLICKED(IDC_BTN_GETSN, &CEcFvDemoDlg::OnBnClickedBtnGetsn)
	ON_BN_CLICKED(IDC_BTN_GETFW, &CEcFvDemoDlg::OnBnClickedBtnGetfw)
	ON_WM_HELPINFO()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BTN_PRESS, &CEcFvDemoDlg::OnBnClickedBtnPress)
	ON_BN_CLICKED(IDC_BTN_PATH1, &CEcFvDemoDlg::OnBnClickedBtnPath1)
	ON_BN_CLICKED(IDC_BTN_PATH2, &CEcFvDemoDlg::OnBnClickedBtnPath2)
	ON_BN_CLICKED(IDC_BTN_PATH3, &CEcFvDemoDlg::OnBnClickedBtnPath3)
	ON_BN_CLICKED(IDC_BTN_FRM_IMG_REG, &CEcFvDemoDlg::OnBnClickedBtnFrmImgReg)
	ON_BN_CLICKED(IDC_BTN_FRM_IMG_VER, &CEcFvDemoDlg::OnBnClickedBtnFrmImgVer)
	ON_BN_CLICKED(IDC_BTN_CANCEL, &CEcFvDemoDlg::OnBnClickedBtnCancel)
END_MESSAGE_MAP()


// CEcFvDemoDlg 消息处理程序

BOOL CEcFvDemoDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 将“关于...”菜单项添加到系统菜单中。

	// IDM_ABOUTBOX 必须在系统命令范围内。
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 设置此对话框的图标。  当应用程序主窗口不是对话框时，框架将自动
	//  执行此操作
	SetIcon(m_hIcon, TRUE);			// 设置大图标
	SetIcon(m_hIcon, FALSE);		// 设置小图标


	//ShowWindow(SW_MINIMIZE);
	// TODO: 在此添加额外的初始化代码
	InitTimeOut();
	m_conn.SetCurSel(0);
	m_timeout.SetCurSel(10);

	m_check_regshowdlg.SetCheck(TRUE);
	m_check_vershowdlg.SetCheck(TRUE);
	m_is_sm4.SetCheck(FALSE);
	m_match_level.SetCurSel(3);
	if (FALSE == IsFvDevOpen)
	{
		ButtonType(FALSE);
	}
	
	return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}

void CEcFvDemoDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 如果向对话框添加最小化按钮，则需要下面的代码
//  来绘制该图标。  对于使用文档/视图模型的 MFC 应用程序，
//  这将由框架自动完成。

void CEcFvDemoDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 用于绘制的设备上下文

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 使图标在工作区矩形中居中
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 绘制图标
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		//CDialogEx::OnPaint();
		CPaintDC dc(this);
		CRect rect;
		GetClientRect(&rect);
		dc.FillSolidRect(rect, RGB(165, 203, 247));

	}
}

//当用户拖动最小化窗口时系统调用此函数取得光标
//显示。
HCURSOR CEcFvDemoDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

DWORD WINAPI FvFunIdx(LPVOID paramter) 
{
	int nRet = -1;
	CEcFvDemoDlg *dlg = (CEcFvDemoDlg*)paramter;
	
	if ((dlg->nFvFuncIdx == FV_GET_REG) || (dlg->nFvFuncIdx ==  FV_GET_VER)||(dlg->nFvFuncIdx == EC_GET_FP_STATUS))
	{
		dlg->ButtonType(FALSE);
	}
	dlg->SetDlgItemText(IDC_STATIC_INFO, "");

	switch (dlg->nFvFuncIdx)
	{
	case FV_GET_REG:
		nRet = dlg->EcFvGetRegInfo();
		break;
	case FV_GET_VER:
		nRet = dlg->EcFvGetVerInfo();
		break;
	case FV_MATCH:
		nRet = dlg->EcFvMatch();
		break;
	case FV_GET_REG_SAVE_IMG:
		nRet = dlg->EcFvSaveRegBmp();
		break;
	case FV_GET_VER_SAVE_IMG:
		nRet = dlg->EcFvSaveVerBmp();
		break;
	case EC_GET_DEVSN:
		nRet = dlg->EcGetDevSn();
		break;
	case EC_FIND_DEV:
		nRet = dlg->EcFindDev();
		break;
	case EC_GET_FW:
		nRet = dlg->EcGetFwVersion();
		break;
	case EC_GET_FP_STATUS:
		nRet = dlg->EcChkPressed(); 
		break;
	case EC_FRM_IMG_REG_MUT:
		nRet = dlg->EcFrmImgRegMut();
		break;
	case EC_FRM_IMG_VER_MUT:
		nRet = dlg->EcFrmImgVerMut();
		break;
	case EC_SET_CANCEL:
		nRet = dlg->EcCancel();
		break;
	default:
		break;
	}

	if(TRUE == IsFvDevOpen){ dlg->ButtonType(TRUE);}
	
	return nRet;
}

void CEcFvDemoDlg::OnBnClickedBtnReg()
{
	nFvFuncIdx = FV_GET_REG;
	SetDlgItemText(IDC_EDIT_REG,"");
	HANDLE pThreadHandle = CreateThread(NULL, 0, FvFunIdx,(LPVOID)this, 0, NULL);
	if (NULL == pThreadHandle) 
	{
		SetDlgItemText(IDC_STATIC_INFO, "创建线程失败,请重新打开...");
		return;
	}
	CloseHandle(pThreadHandle); pThreadHandle = NULL;
}


void CEcFvDemoDlg::OnBnClickedBtnVer()
{
	nFvFuncIdx = FV_GET_VER;
	SetDlgItemText(IDC_EDIT_VER, "");
	HANDLE pThreadHandle = CreateThread(NULL, 0, FvFunIdx, (LPVOID)this, 0, NULL);
	if (NULL == pThreadHandle)
	{
		SetDlgItemText(IDC_STATIC_INFO, "创建线程失败,请重新打开...");
		return;
	}
	CloseHandle(pThreadHandle); pThreadHandle = NULL;
}


void CEcFvDemoDlg::OnBnClickedBtnMatch()
{
	nFvFuncIdx = FV_MATCH;
	HANDLE pThreadHandle = CreateThread(NULL, 0, FvFunIdx, (LPVOID)this, 0, NULL);
	if (NULL == pThreadHandle)
	{
		SetDlgItemText(IDC_STATIC_INFO, "创建线程失败,请重新打开...");
		return;
	}
	CloseHandle(pThreadHandle); pThreadHandle = NULL;
}


void CEcFvDemoDlg::OnBnClickedBtnSaveRegImg()
{
	nFvFuncIdx = FV_GET_REG_SAVE_IMG;
	HANDLE pThreadHandle = CreateThread(NULL, 0, FvFunIdx, (LPVOID)this, 0, NULL);
	if (NULL == pThreadHandle)
	{
		SetDlgItemText(IDC_STATIC_INFO, "创建线程失败,请重新打开...");
		return;
	}
	CloseHandle(pThreadHandle); pThreadHandle = NULL;
}


void CEcFvDemoDlg::OnBnClickedBtnSaveVerImg()
{
	nFvFuncIdx = FV_GET_VER_SAVE_IMG;
	HANDLE pThreadHandle = CreateThread(NULL, 0, FvFunIdx, (LPVOID)this, 0, NULL);
	if (NULL == pThreadHandle)
	{
		SetDlgItemText(IDC_STATIC_INFO, "创建线程失败,请重新打开...");
		return;
	}
	CloseHandle(pThreadHandle); pThreadHandle = NULL;
}


void CEcFvDemoDlg::OnBnClickedBtnFindDev()
{
	nFvFuncIdx = EC_FIND_DEV;
	HANDLE pThreadHandle = CreateThread(NULL, 0, FvFunIdx, (LPVOID)this, 0, NULL);
	if (NULL == pThreadHandle)
	{
		SetDlgItemText(IDC_STATIC_INFO, "创建线程失败,请重新打开...");
		return;
	}
	CloseHandle(pThreadHandle); pThreadHandle = NULL;
}


void CEcFvDemoDlg::OnBnClickedBtnGetsn()
{
	nFvFuncIdx = EC_GET_DEVSN;
	HANDLE pThreadHandle = CreateThread(NULL, 0, FvFunIdx, (LPVOID)this, 0, NULL);
	if (NULL == pThreadHandle)
	{
		SetDlgItemText(IDC_STATIC_INFO, "创建线程失败,请重新打开...");
		return;
	}
	CloseHandle(pThreadHandle); pThreadHandle = NULL;
}


void CEcFvDemoDlg::OnBnClickedBtnGetfw()
{
	nFvFuncIdx = EC_GET_FW;
	HANDLE pThreadHandle = CreateThread(NULL, 0, FvFunIdx, (LPVOID)this, 0, NULL);
	if (NULL == pThreadHandle)
	{
		SetDlgItemText(IDC_STATIC_INFO, "创建线程失败,请重新打开...");
		return;
	}
	CloseHandle(pThreadHandle); pThreadHandle = NULL;
}


void CEcFvDemoDlg::OnBnClickedBtnPress()
{
	nFvFuncIdx = EC_GET_FP_STATUS;
	HANDLE pThreadHandle = CreateThread(NULL, 0, FvFunIdx, (LPVOID)this, 0, NULL);
	if (NULL == pThreadHandle)
	{
		SetDlgItemText(IDC_STATIC_INFO, "创建线程失败,请重新打开...");
		return;
	}
	CloseHandle(pThreadHandle); pThreadHandle = NULL;
}


int CEcFvDemoDlg::EcFvGetRegInfo()
{
	int nRet = -1;
	int nTimeOut = 0;
	CString str = "";
	char *pRegBuf = NULL;

	SetDlgItemText(IDC_STATIC_INFO, "开始注册指静脉模板数据(按捺三次)...");

	/*---获取超时时间---*/
	nTimeOut = (m_timeout.GetCurSel() + 20) * 1000;

	/*---设定超时时间--*/
	TcExtnEntry(FvHandle, 0, 6, nTimeOut, NULL);
	/*---设定是否弹出窗体--*/
	if (0 == m_check_regshowdlg.GetCheck())
	{
		TcExtnEntry(FvHandle, 0, 16, FALSE, NULL);
	}
	else {
		TcExtnEntry(FvHandle, 0, 16, TRUE, NULL);
	}
	/*---设定是否加密--*/
	if (0 == m_is_sm4.GetCheck())
	{
		TcExtnEntry(FvHandle, 0, 70, FALSE, NULL);
	}
	else {
		TcExtnEntry(FvHandle, 0, 70, TRUE, NULL);
	}

	/*---申请内存--*/
	pRegBuf = (char *)malloc(EC_FV_MUT_SIZE);
	if (NULL == pRegBuf) 
	{
		str.Format("申请内存空间失败.错误码[%d]", TCY_NMEM);
		nRet = TCY_NMEM; goto TheEnd;
	}
	memset(pRegBuf, '\0', EC_FV_MUT_SIZE);


	/*---注册模板---*/
	nRet = TcDoTemplet(FvHandle, pRegBuf);
	if (nRet < 0) 
	{
		str.Format("注册指静脉模板数据失败.错误码[%d]", nRet);
		if (TCY_NLNK == nRet) { IsFvDevOpen = FALSE; ButtonType(FALSE); }
		goto TheEnd;
	}
	str.Format("%s", pRegBuf);
	SetDlgItemText(IDC_EDIT_REG, str);
	str.Empty(); str.Format("注册指静脉模板数据成功.数据长度[%d]", nRet);
	
TheEnd:

	SetDlgItemText(IDC_STATIC_INFO, str);
	
	/*---释放内存---*/
	if (NULL != pRegBuf) { free(pRegBuf); pRegBuf = NULL; }
	
	return nRet;
}


int CEcFvDemoDlg::EcFvGetVerInfo()
{
	int nRet = -1;
	int nTimeOut = 0;
	CString str = "";
	char *pVerBuf = NULL;

	SetDlgItemText(IDC_STATIC_INFO, "开始采集指静脉特征数据(按捺一次)...");

	
	/*---获取超时时间---*/
	nTimeOut = (m_timeout.GetCurSel() + 20) * 1000;
	/*---设定超时时间--*/
	TcExtnEntry(FvHandle,0, 7, nTimeOut,NULL);

	/*---设定是否弹出窗体--*/
	if (0 == m_check_vershowdlg.GetCheck())
	{
		TcExtnEntry(FvHandle, 0, 17, FALSE, NULL);
	}
	else {
		TcExtnEntry(FvHandle, 0, 17, TRUE, NULL);
	}
	/*---设定是否加密--*/
	if (0 == m_is_sm4.GetCheck())
	{
		TcExtnEntry(FvHandle, 0, 70, FALSE, NULL);
	}
	else {
		TcExtnEntry(FvHandle, 0, 70, TRUE, NULL);
	}
	/*---申请内存--*/
	pVerBuf = (char *)malloc(EC_FV_MUT_SIZE);
	if (NULL == pVerBuf)
	{
		str.Format("申请内存空间失败.错误码[%d]", TCY_NMEM);
		nRet = TCY_NMEM; goto TheEnd;
	}
	memset(pVerBuf, '\0', EC_FV_MUT_SIZE);

	/*---采集特征---*/
	nRet = TcDoFeature(FvHandle, pVerBuf);
	if (nRet < 0)
	{
		str.Format("采集指静脉特征数据失败.错误码[%d]", nRet);
		if (TCY_NLNK == nRet) { IsFvDevOpen = FALSE; ButtonType(FALSE); }
		goto TheEnd;
	}
	str.Format("%s", pVerBuf);
	SetDlgItemText(IDC_EDIT_VER, str);
	str.Empty(); str.Format("采集指静脉特征数据成功.数据长度[%d]", nRet);

TheEnd:

	SetDlgItemText(IDC_STATIC_INFO, str);
	
	/*---释放内存---*/
	if (NULL != pVerBuf) { free(pVerBuf); pVerBuf = NULL; }

	return nRet;
}


int CEcFvDemoDlg::EcFvMatch()
{
	int nRet = -1;
	int nLevel = 3;
	CString str = "";
	char *pRegBuf = NULL;
	char *pVerBuf = NULL;

	/*---申请内存--*/
	pRegBuf = (char *)malloc(EC_FV_MUT_SIZE);
	pVerBuf = (char *)malloc(EC_FV_MUT_SIZE);
	if ((NULL == pRegBuf)|| (NULL == pVerBuf))
	{
		str.Format("申请内存空间失败.错误码[%d]", TCY_NMEM);
		nRet = TCY_NMEM; goto TheEnd;
	}
	memset(pRegBuf, '\0', EC_FV_MUT_SIZE);
	memset(pVerBuf, '\0', EC_FV_MUT_SIZE);

	/*---获取模板数据---*/
	if (0 == GetDlgItemText(IDC_EDIT_REG, str)) 
	{
		str.Format("请先注册指静脉模板数据...");
		goto TheEnd;
	}
	strcpy(pRegBuf, str.GetBuffer());
	str.Empty();

	/*---获取数据---*/
	if (0 == GetDlgItemText(IDC_EDIT_VER, str))
	{
		str.Format("请先采集指静脉特征数据...");
		goto TheEnd;
	}
	strcpy(pVerBuf, str.GetBuffer());

	/*---比对---*/
	nLevel = m_match_level.GetCurSel();
	if ((nLevel < 0) || (nLevel > 5)) { nLevel = 3; }
	nRet = TcSafeMatch(FvHandle, pVerBuf, pRegBuf, nLevel);
	if (nRet < 0) 
	{
		str.Format("抱歉，指静脉比对失败.错误码[%d]",nRet); goto TheEnd;
	}
	str.Format("恭喜您，指静脉比对成功[%d]", nRet);

TheEnd:

	SetDlgItemText(IDC_STATIC_INFO, str);

	/*---释放内存---*/
	if (NULL != pRegBuf) { free(pVerBuf); pVerBuf = NULL; }
	if (NULL != pVerBuf) { free(pVerBuf); pVerBuf = NULL; }
	
	return nRet;
}


int CEcFvDemoDlg::EcFvSaveRegBmp()
{
	int nRet = -1;
	CString str = "";
	char *pImg1 = NULL;
	char *pImg2 = NULL;
	char *pImg3 = NULL;

	/*---申请内存--*/
	pImg1 = (char *)malloc(EC_MALLOC_SIZE);
	pImg2 = (char *)malloc(EC_MALLOC_SIZE);
	pImg3 = (char *)malloc(EC_MALLOC_SIZE);
	if ((NULL == pImg1) || (NULL == pImg2) || (NULL == pImg3))
	{
		str.Format("申请内存空间失败.错误码[%d]", TCY_NMEM);
		nRet = TCY_NMEM; goto TheEnd;
	}
	memset(pImg1, '\0', EC_MALLOC_SIZE);
	memset(pImg2, '\0', EC_MALLOC_SIZE);
	memset(pImg3, '\0', EC_MALLOC_SIZE);

	/*---获取图片--*/
	nRet = TcGetImgDat(FvHandle, 0, pImg1); 
	if(nRet < 0)
	{
		if (TCY_FILE == nRet)
		{
			str.Format("请先注册指静脉模板数据.错误码[%d]...", nRet);
		}
		else {
			str.Format("获取第一张指静脉图片数据失败.错误码[%d]", nRet);
		}
		goto TheEnd;
	}
	nRet = TcGetImgDat(FvHandle, 1, pImg2);
	if (nRet < 0)
	{
		if (TCY_FILE == nRet)
		{
			str.Format("请先注册指静脉模板数据.错误码[%d]...", nRet);
		}
		else {
			str.Format("获取第二张指静脉图片数据失败.错误码[%d]", nRet);
		}
		goto TheEnd;
	}
	nRet = TcGetImgDat(FvHandle, 2, pImg3);
	if (nRet < 0)
	{
		if (TCY_FILE == nRet)
		{
			str.Format("请先注册指静脉模板数据.错误码[%d]...", nRet);
		}
		else {
			str.Format("获取第三张指静脉图片数据失败.错误码[%d]", nRet);
		}
		goto TheEnd;
	}

	/*---保存图片--*/
	nRet = TcSaveAsBmp("EcFvRegImg1.bmp", pImg1); 
	if (nRet < 0)
	{ 
		str.Format("保存第一张指静脉图片[EcFvRegImg1.bmp]数据失败.错误码[%d]", nRet);
		goto TheEnd;
	}
	nRet = TcSaveAsBmp("EcFvRegImg2.bmp", pImg2);
	if (nRet < 0)
	{ 
		str.Format("保存第二张指静脉图片[EcFvRegImg2.bmp]数据失败.错误码[%d]", nRet); 
		goto TheEnd; 
	}
	nRet = TcSaveAsBmp("EcFvRegImg3.bmp", pImg3);
	if (nRet < 0)
	{ 
		str.Format("保存第三张指静脉图片[EcFvRegImg3.bmp]数据失败.错误码[%d]", nRet); 
		goto TheEnd; 
	}
	str.Format("保存三张指静脉图片数据成功");
TheEnd:

	SetDlgItemText(IDC_STATIC_INFO, str);

	/*---释放内存---*/
	if (NULL != pImg1) { free(pImg1); pImg1 = NULL; }
	if (NULL != pImg2) { free(pImg2); pImg2 = NULL; }
	if (NULL != pImg3) { free(pImg3); pImg3 = NULL; }

	return nRet;
}


int CEcFvDemoDlg::EcFvSaveVerBmp()
{
	int nRet = -1;
	CString str = "";
	char *pImg = NULL;

	/*---申请内存--*/
	pImg = (char *)malloc(EC_MALLOC_SIZE);
	if (NULL == pImg)
	{
		str.Format("申请内存空间失败.错误码[%d]", TCY_NMEM);
		nRet = TCY_NMEM; goto TheEnd;
	}
	memset(pImg, '\0', EC_MALLOC_SIZE);

	/*---获取图片--*/
	nRet = TcGetImgDat(FvHandle, 4, pImg);
	if (nRet < 0)
	{
		if (TCY_FILE == nRet)
		{
			str.Format("请先采集指静脉特征数据.错误码[%d]...", nRet);
		}else{
			str.Format("获取指静脉图片数据失败.错误码[%d]", nRet);
		}
		goto TheEnd;
	}

	/*---保存图片--*/
	nRet = TcSaveAsBmp("EcFvVerImg.bmp", pImg);
	if (nRet < 0)
	{
		str.Format("保存一张指静脉图片数据失败.错误码[%d]", nRet);
		goto TheEnd;
	}
	str.Format("保存一张指静脉图片数据成功.数据长度[%d]",nRet);
TheEnd:

	SetDlgItemText(IDC_STATIC_INFO, str);
	/*---释放内存---*/
	if (NULL != pImg) { free(pImg); pImg = NULL; }

	return nRet;
}


int CEcFvDemoDlg::EcGetDevSn()
{
	int nRet = -1;
	CString str = "";
	char pDevSn[64] = {'\0'};
	
 	/*---获取设备SN信息---*/
	nRet = TcReadDevSn(FvHandle, pDevSn);
	if (nRet < 0)
	{
		if (TCY_NLNK == nRet) { IsFvDevOpen = FALSE; ButtonType(FALSE); }
		str.Format("获取指静脉序列号信息失败.错误码[%d]", nRet);
	}
	else {
		str.Format("指静脉序列号:[%s]", pDevSn);
	}

	SetDlgItemText(IDC_STATIC_INFO, str);

	return nRet;
}


int CEcFvDemoDlg::EcFindDev()
{
	int nRet = -1;
	CString str = "";

	/*---探测设备---*/
	nRet = TcWhereAreu(0, 10, 0, 0, NULL);
	if (nRet < 0)
	{
		str.Format("未发现指静脉设备.错误码[%d]", nRet);
		IsFvDevOpen = FALSE;
		ButtonType(FALSE);
		goto TheEnd;
	}
	if (TRUE == IsFvDevOpen) 
	{
		str.Format("已找到指静脉设备[%d]", nRet); goto TheEnd;
	}

	/*---尝试打开设备---*/
	if ((nRet = EcOpenFvDev()) < 0) 
	{
		IsFvDevOpen = FALSE;
		str.Format("已找到指静脉设备/但打开设备失败/无授权.错误码[%d]", nRet);
		goto TheEnd;
	}

TheEnd:

	SetDlgItemText(IDC_STATIC_INFO, str);

	return nRet;
}


int CEcFvDemoDlg::EcGetFwVersion()
{
	int nRet = -1;
	char pFwVer[128] = {'\0'};
	CString str = "";

  	/*---获取固件版本---*/
	nRet = TcGetDevVsin(FvHandle, pFwVer);
	if (nRet < 0) 
	{
		if (TCY_NLNK == nRet) { IsFvDevOpen = FALSE; ButtonType(FALSE); }
		str.Format("获取指静脉设备固件版本信息失败.错误码[%d]",nRet);
	}
	else {
		str.Format("指静脉设备固件版本:%s", pFwVer);
	}

	SetDlgItemText(IDC_STATIC_INFO, str);

 	return nRet;
}


int CEcFvDemoDlg::ButtonType(bool bType)
{
	
	GetDlgItem(IDC_BTN_REG)->EnableWindow(bType);
	GetDlgItem(IDC_BTN_VER)->EnableWindow(bType);
	
	GetDlgItem(IDC_BTN_MATCH)->EnableWindow(bType);
	GetDlgItem(IDC_BTN_GETSN)->EnableWindow(bType);
	GetDlgItem(IDC_BTN_GETFW)->EnableWindow(bType);
	GetDlgItem(IDC_BTN_PRESS)->EnableWindow(bType);
	
	GetDlgItem(IDC_CMB_TIMEOUT)->EnableWindow(bType);
	GetDlgItem(IDC_BTN_FIND_DEV)->EnableWindow(bType);
	GetDlgItem(IDC_CMB_MATCH_LEVEL)->EnableWindow(bType);
	GetDlgItem(IDC_BTN_SAVE_REG_IMG)->EnableWindow(bType);
	GetDlgItem(IDC_BTN_SAVE_VER_IMG)->EnableWindow(bType);
	
	GetDlgItem(IDC_BTN_PATH1)->EnableWindow(bType);
	GetDlgItem(IDC_BTN_PATH2)->EnableWindow(bType);
	GetDlgItem(IDC_BTN_PATH3)->EnableWindow(bType);

	GetDlgItem(IDC_EDIT_PATH1)->EnableWindow(bType);
	GetDlgItem(IDC_EDIT_PATH2)->EnableWindow(bType);
	GetDlgItem(IDC_EDIT_PATH3)->EnableWindow(bType);
	
	GetDlgItem(IDC_BTN_FRM_IMG_REG)->EnableWindow(bType);
	GetDlgItem(IDC_BTN_FRM_IMG_VER)->EnableWindow(bType);
	
	GetDlgItem(IDC_CHK_REGSHOW)->EnableWindow(bType);
	GetDlgItem(IDC_CHK_VERSHOW)->EnableWindow(bType);
	GetDlgItem(IDC_CHK_SM4)->EnableWindow(bType);
	
	//防止重影
	GetDlgItem(IDC_CHK_REGSHOW)->ShowWindow(FALSE);
	GetDlgItem(IDC_CHK_REGSHOW)->ShowWindow(TRUE);
	GetDlgItem(IDC_CHK_VERSHOW)->ShowWindow(FALSE);
	GetDlgItem(IDC_CHK_VERSHOW)->ShowWindow(TRUE);
	GetDlgItem(IDC_CHK_SM4)->ShowWindow(FALSE);
	GetDlgItem(IDC_CHK_SM4)->ShowWindow(TRUE);

	if (FALSE == IsFvDevOpen) 
	{
		GetDlgItem(IDC_BTN_FIND_DEV)->EnableWindow(TRUE);

	}
	if(FALSE == bType)
	{
		GetDlgItem(IDC_BTN_CANCEL)->EnableWindow(TRUE);
	}

	return 0;
}


BOOL CEcFvDemoDlg::OnHelpInfo(HELPINFO* pHelpInfo)
{
	MessageBox("小鬼,不要乱按...", "提示信息", MB_OK);
	return (TRUE);
	return CDialogEx::OnHelpInfo(pHelpInfo);
}


HBRUSH CEcFvDemoDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);
	int CtlId = pWnd->GetDlgCtrlID();

	//设置静态编辑控件透明背景颜色(组框控件排除在外)
	if ((nCtlColor == CTLCOLOR_STATIC) && (CtlId != IDC_STATIC_INFO) && (CtlId !=  IDC_COMBO1)
		  && (CtlId != IDC_EDIT_PATH1) && (CtlId != IDC_EDIT_PATH2) && (CtlId != IDC_EDIT_PATH3))
	{
		//设置背景颜色
		pDC->SetBkMode(TRANSPARENT);
		//返回一个空画刷（仅静态控件好用）
		hbr = (HBRUSH)GetStockObject(NULL_BRUSH);
	}

 	return hbr;
}


int CEcFvDemoDlg::InitTimeOut()
{
	int i = 0;
	char pTimeOutBuf[12] = {'\0'};

	for (i = 20;i < 50;i++) 
	{
		memset(pTimeOutBuf,'\0',sizeof(pTimeOutBuf));
		sprintf(pTimeOutBuf, "%d", (i * 1000));
		m_timeout.AddString(pTimeOutBuf);
	}
	return 0;
}
 

int CEcFvDemoDlg::EcChkPressed()
{
	int nRet = -1;
	int nFrtSts = 0 ,nBckSts = 0;
	CString str = "";
	DWORD nTimeOut = ((m_timeout.GetCurSel() + 20) * 1000);
	DWORD nStartTime = GetTickCount();
	DWORD nRemainTime = 0;

	while (1) 
	{
		str.Empty();
		/*---判断是否超时---*/
		if ((GetTickCount() - nStartTime) >= nTimeOut)
		{
			SetDlgItemText(IDC_STATIC_INFO, "探测手指状态超时...");
			goto TheEnd;
		}

		/*---探测手指--*/
		nRet = TcChkPressed(FvHandle, &nFrtSts, &nBckSts);
		if (nRet < 0) 
		{
			if (TCY_NLNK == nRet) { IsFvDevOpen = FALSE; ButtonType(FALSE); }
			str.Empty(); str.Format("探测手指状态失败.错误码[%d]", nRet);
			SetDlgItemText(IDC_STATIC_INFO, str); goto TheEnd;
		}
		if (nFrtSts > 1) { nFrtSts = 1; }
		if (nBckSts >= 1) { nBckSts = 2; }
	
		nRet = nFrtSts + nBckSts;
		nRemainTime = ((nTimeOut - (GetTickCount() - nStartTime)) / 1000);
		switch (nRet)
		{
		case 0:
			str.Format("前触点:[未按捺]，后触点:[未按捺]	剩余 %02d 秒...", nRemainTime);
			break;
		case 1:
			str.Format("前触点:[已按捺]，后触点:[未按捺]	剩余 %02d 秒...", nRemainTime);
			break;
		case 2:
			str.Format("前触点:[未按捺]，后触点:[已按捺]	剩余 %02d 秒...", nRemainTime);
			break;
		case 3:
			str.Format("前触点:[已按捺]，后触点:[已按捺]	剩余 %02d 秒...", nRemainTime);
			break;
		default:
			break;
		}
		SetDlgItemText(IDC_STATIC_INFO, str); Sleep(100);
	}/*---while end---*/

 
TheEnd: 

	return nRet;
}

void CEcFvDemoDlg::OnBnClickedBtnPath1()
{
	CFileDialog Open(TRUE, "*.bmp", NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, "Bitmap Files (*.bmp)|*.bmp|All Files (*.*)|*.*||", NULL);
	if (Open.DoModal() == IDOK)
	{
		SetDlgItemText(IDC_EDIT_PATH1, Open.GetPathName());
		SetDlgItemText(IDC_STATIC_INFO, "选择指静脉图片1路径成功");
	}
	else {
		SetDlgItemText(IDC_STATIC_INFO, "选择指静脉图片1路径失败/选择取消");
	}
}


void CEcFvDemoDlg::OnBnClickedBtnPath2()
{
	CFileDialog Open(TRUE, "*.bmp", NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, "Bitmap Files (*.bmp)|*.bmp|All Files (*.*)|*.*||", NULL);
	if (Open.DoModal() == IDOK)
	{
		SetDlgItemText(IDC_EDIT_PATH2, Open.GetPathName());
		SetDlgItemText(IDC_STATIC_INFO, "选择指静脉图片2路径成功");
	}
	else {
		SetDlgItemText(IDC_STATIC_INFO, "选择指静脉图片2路径失败/选择取消");
	}
}


void CEcFvDemoDlg::OnBnClickedBtnPath3()
{
	CFileDialog Open(TRUE, "*.bmp", NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, "Bitmap Files (*.bmp)|*.bmp|All Files (*.*)|*.*||", NULL);
	if (Open.DoModal() == IDOK)
	{
		SetDlgItemText(IDC_EDIT_PATH3, Open.GetPathName());
		SetDlgItemText(IDC_STATIC_INFO, "选择指静脉图片3路径成功");
	}
	else {
		SetDlgItemText(IDC_STATIC_INFO, "选择指静脉图片3路径失败/选择取消");
	}
}


void CEcFvDemoDlg::OnBnClickedBtnFrmImgReg()
{
	
	nFvFuncIdx = EC_FRM_IMG_REG_MUT;
	SetDlgItemText(IDC_EDIT_REG, "");
	HANDLE pThreadHandle = CreateThread(NULL, 0, FvFunIdx, (LPVOID)this, 0, NULL);
	if (NULL == pThreadHandle)
	{
		SetDlgItemText(IDC_STATIC_INFO, "创建线程失败,请重新打开...");
		return;
	}
	CloseHandle(pThreadHandle); pThreadHandle = NULL;
}


void CEcFvDemoDlg::OnBnClickedBtnFrmImgVer()
{
	nFvFuncIdx = EC_FRM_IMG_VER_MUT;
	SetDlgItemText(IDC_EDIT_VER, "");
	HANDLE pThreadHandle = CreateThread(NULL, 0, FvFunIdx, (LPVOID)this, 0, NULL);
	if (NULL == pThreadHandle)
	{
		SetDlgItemText(IDC_STATIC_INFO, "创建线程失败,请重新打开...");
		return;
	}
	CloseHandle(pThreadHandle); pThreadHandle = NULL;
}


int CEcFvDemoDlg::EcFrmImgRegMut()
{
	int nRet = -1;
	CString str = "";
	char pImgPath1[MAX_PATH] = {'\0'};
	char pImgPath2[MAX_PATH] = { '\0' };
	char pImgPath3[MAX_PATH] = { '\0' };
	char *pImg1 = NULL;
	char *pImg2 = NULL;
	char *pImg3 = NULL;
	char *pRegBuf = NULL;

	if ((nRet = GetDlgItemText(IDC_EDIT_PATH1, str)) <= 0)
	{
		str.Empty(); str.Format("请选择第一张指静脉图片的路径..."); goto TheEnd;
	}
	strcpy(pImgPath1, str.GetBuffer());str.Empty();
	if ((nRet = GetDlgItemText(IDC_EDIT_PATH2, str)) <= 0)
	{
		str.Empty(); str.Format("请选择第二张指静脉图片的路径..."); goto TheEnd;
	}
	strcpy(pImgPath2, str.GetBuffer()); str.Empty();
	if ((nRet = GetDlgItemText(IDC_EDIT_PATH3, str)) <= 0)
	{
		str.Empty(); str.Format("请选择第三张指静脉图片的路径..."); goto TheEnd;
	}
	strcpy(pImgPath3, str.GetBuffer()); str.Empty();
 
	/*---申请内存--*/
	pImg1 = (char *)malloc(EC_MALLOC_SIZE);
	pImg2 = (char *)malloc(EC_MALLOC_SIZE);
	pImg3 = (char *)malloc(EC_MALLOC_SIZE);
	pRegBuf = (char *)malloc(EC_FV_MUT_SIZE);
	if ((NULL == pImg1) || (NULL == pImg2) || (NULL == pImg3)||(NULL == pRegBuf))
	{
		str.Format("申请内存空间失败.错误码[%d]", TCY_NMEM);
		nRet = TCY_NMEM; goto TheEnd;
	}
	memset(pImg1, '\0', EC_MALLOC_SIZE);
	memset(pImg2, '\0', EC_MALLOC_SIZE);
	memset(pImg3, '\0', EC_MALLOC_SIZE);
	memset(pRegBuf, '\0', EC_FV_MUT_SIZE);

	/*---加载图片--*/
	if ((nRet = TcLoadFrBmp(pImgPath1, pImg1, FORMAT_BASE64)) <= 0)
	{
		str.Format("加载指静脉图片1的数据失败.错误码[%d]", TCY_FAIL);
		nRet = TCY_FAIL; goto TheEnd;
	}
	if ((nRet = TcLoadFrBmp(pImgPath2, pImg2, FORMAT_BASE64)) <= 0)
	{
		str.Format("加载指静脉图片2的数据失败.错误码[%d]", TCY_FAIL);
		nRet = TCY_FAIL; goto TheEnd;
	}
	if ((nRet = TcLoadFrBmp(pImgPath3, pImg3, FORMAT_BASE64)) <= 0)
	{
		str.Format("加载指静脉图片3的数据失败.错误码[%d]", TCY_FAIL);
		nRet = TCY_FAIL; goto TheEnd;
	}

	/*---合成模板--*/
	nRet = TcTplFrmImg(FvHandle, pImg1, pImg2, pImg3, NULL, pRegBuf);
	if (nRet < 0) 
	{
		str.Format("合成指静脉模板数据失败.错误码[%d]", nRet);
		if (TCY_NLNK == nRet) { IsFvDevOpen = FALSE; ButtonType(FALSE); }
		goto TheEnd;
	}

	str.Format("%s",pRegBuf);
	SetDlgItemText(IDC_EDIT_REG, str);
	str.Empty(); str.Format("合成指静脉模板数据成功.数据长度[%d]", nRet);
TheEnd:

	SetDlgItemText(IDC_STATIC_INFO, str);

	/*---释放内存---*/
	if (NULL != pImg1) { free(pImg1); pImg1 = NULL; }
	if (NULL != pImg2) { free(pImg2); pImg2 = NULL; }
	if (NULL != pImg3) { free(pImg3); pImg3 = NULL; }
	if (NULL != pRegBuf) { free(pRegBuf); pRegBuf = NULL; }
 
	return nRet;
}


int CEcFvDemoDlg::EcFrmImgVerMut()
{
	int nRet = -1;
	CString str = "";
	char pImgPath[MAX_PATH] = { '\0' };
	char *pImg = NULL;
	char *pBase64Img = NULL;
	char *pVerBuf = NULL;

	if ((nRet = GetDlgItemText(IDC_EDIT_PATH1, str)) <= 0)
	{
		str.Empty(); str.Format("请选择第一张指静脉图片的路径..."); goto TheEnd;
	}
	strcpy(pImgPath, str.GetBuffer()); str.Empty();
	 

	/*---申请内存--*/
	pImg = (char *)malloc(EC_MALLOC_SIZE);
	pBase64Img = (char *)malloc(EC_MALLOC_SIZE);
	pVerBuf = (char *)malloc(EC_FV_MUT_SIZE);
	if ((NULL == pImg) ||(NULL == pBase64Img)|| (NULL == pVerBuf))
	{
		str.Format("申请内存空间失败.错误码[%d]", TCY_NMEM);
		nRet = TCY_NMEM; goto TheEnd;
	}
	memset(pImg, '\0', EC_MALLOC_SIZE);
	memset(pVerBuf, '\0', EC_FV_MUT_SIZE);

	/*---加载图片--*/
	if ((nRet = TcLoadFrBmp(pImgPath, pImg, FORMAT_BASE64)) <= 0)
	{
		str.Format("加载指静脉图片1数据失败.错误码[%d]", TCY_FAIL);
		nRet = TCY_FAIL; goto TheEnd;
	}

	/*---提取特征--*/
	nRet = TcFeaFrmImg(FvHandle, pImg, pVerBuf);
	if (nRet < 0)
	{
		str.Format("提取指静脉特征数据失败.错误码[%d]", nRet);
		if (TCY_NLNK == nRet) { IsFvDevOpen = FALSE; ButtonType(FALSE); }
		goto TheEnd;
	}

	str.Format("%s", pVerBuf);
	SetDlgItemText(IDC_EDIT_VER, str);
	str.Empty(); str.Format("提取指静脉特征数据成功.数据长度[%d]", nRet);
TheEnd:

	SetDlgItemText(IDC_STATIC_INFO, str);

	/*---释放内存---*/
	if (NULL != pImg) { free(pImg); pImg = NULL; }
	if (NULL != pVerBuf) { free(pVerBuf); pVerBuf = NULL; }
	if (NULL != pBase64Img) { free(pBase64Img); pBase64Img = NULL; }
	
 	return nRet;
}


int CEcFvDemoDlg::EcOpenFvDev()
{
	int nRet = -1;
	if (NULL != FvHandle) { TcDeleteHDL(FvHandle); FvHandle = NULL; }
	FvHandle = TcCreateHDL(0, 0, 0, 0);
	if (NULL == FvHandle)
	{
		IsFvDevOpen = FALSE;
		nRet = TCY_NLNK;
	}
	else {
		IsFvDevOpen = TRUE;
		nRet = TCY_SUCC;
	}

	return nRet;
}


int CEcFvDemoDlg::EcCancel()
{
	TcExtnEntry(FvHandle, 0, EC_SET_CANECL, TRUE, NULL);
	return 0;
}


void CEcFvDemoDlg::OnBnClickedBtnCancel()
{
	nFvFuncIdx = EC_SET_CANCEL;
	SetDlgItemText(IDC_EDIT_REG, "");
	HANDLE pThreadHandle = CreateThread(NULL, 0, FvFunIdx, (LPVOID)this, 0, NULL);
	if (NULL == pThreadHandle)
	{
		SetDlgItemText(IDC_STATIC_INFO, "创建线程失败,请重新打开...");
		return;
	}
	CloseHandle(pThreadHandle); pThreadHandle = NULL;
}


