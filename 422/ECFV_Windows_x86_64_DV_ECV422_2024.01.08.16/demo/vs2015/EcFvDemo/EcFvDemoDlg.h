
// EcFvDemoDlg.h : 头文件
//

#pragma once
#include "afxwin.h"


// CEcFvDemoDlg 对话框
class CEcFvDemoDlg : public CDialogEx
{
// 构造
public:
	CEcFvDemoDlg(CWnd* pParent = NULL);	// 标准构造函数
	virtual ~CEcFvDemoDlg();
// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ECFVDEMO_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 支持
	

// 实现
protected:
	HICON m_hIcon;

	// 生成的消息映射函数
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	int nFvFuncIdx;
	CComboBox m_conn;
	afx_msg void OnBnClickedBtnReg();
	afx_msg void OnBnClickedBtnVer();
	afx_msg void OnBnClickedBtnMatch();
	afx_msg void OnBnClickedBtnSaveRegImg();
	afx_msg void OnBnClickedBtnSaveVerImg();
	afx_msg void OnBnClickedBtnFindDev();
	afx_msg void OnBnClickedBtnGetsn();
	afx_msg void OnBnClickedBtnGetfw();
	int EcFvGetRegInfo();
	int EcFvGetVerInfo();
	int EcFvMatch();
	int EcFvSaveRegBmp();
	int EcFvSaveVerBmp();
	int EcGetDevSn();
	int EcFindDev();
	int EcGetFwVersion();
	int ButtonType(bool bType);
	afx_msg BOOL OnHelpInfo(HELPINFO* pHelpInfo);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	CComboBox m_timeout;
	int InitTimeOut();
	int EcChkPressed();
	afx_msg void OnBnClickedBtnPress();
	afx_msg void OnBnClickedBtnPath1();
	afx_msg void OnBnClickedBtnPath2();
	afx_msg void OnBnClickedBtnPath3();
	afx_msg void OnBnClickedBtnFrmImgReg();
	afx_msg void OnBnClickedBtnFrmImgVer();
	int EcFrmImgRegMut();
	int EcFrmImgVerMut();
	int EcOpenFvDev();
	CButton m_check_regshowdlg;
	CButton m_check_vershowdlg;
	CButton m_is_sm4;
	CComboBox m_match_level;
	int EcCancel();
	afx_msg void OnBnClickedBtnCancel();
};
