
// BACnet Test ModuleDlg.h : header file
//

#pragma once
#include "afxcmn.h"
#include "BTMline.h"
#include "afxwin.h"
#include <vector>
//#include "C:\Program Files (x86)\Microsoft Visual Studio 11.0\VC\atlmfc\include\afxwin.h"

// CBACnetTestModuleDlg dialog
class CBACnetTestModuleDlg : public CDialog
{
// Construction
public:
	CBACnetTestModuleDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	enum { IDD = IDD_BACNETTESTMODULE_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
	//afx_msg void OnTimer(UINT nIDEvent);

	CTime	tnow;		// Used in OnTimer
	CString timestring; // Used in OnTimer

public:
	std::vector<BTMline> mybtm; 
	CListCtrl m_datalist;
	CListBox m_status;
	afx_msg void OnBnClickedLaunch();
	afx_msg void OnBnClickedStart();
	CButton m_start;
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	CEdit m_datetime_display;
	afx_msg void OnBnClickedResettimes();
	afx_msg void OnBnClickedAddevent();
	void UpdateDevices();
	// Updates the display of BTMlines
	int UpdateEvents();
	// index of TRlist to start display at
	int DisplayLineStart;
	CButton m_AddEvent;
	CButton m_ResetTimes;
	//int m_linespin;
	afx_msg void OnDeltaposLinespin(NMHDR *pNMHDR, LRESULT *pResult);
	CSpinButtonCtrl m_linespin;
	afx_msg void OnFileSavetofile();
	afx_msg void OnFileReadfromfile();
	afx_msg void OnBnClickedSetsavefile();
	afx_msg void OnBnClickedOk();
	int PreTranslateMessage(MSG *pMsg);
	//afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnBnClickedSetsavefile2();
	CButton m_setsavefile;
	CButton m_netscan;
	afx_msg void OnFileResetvalues();
	CStatic m_compile_time;
	afx_msg void OnRuntimeoptionsSendoutofservice();
	void SetPriorityLevelMenu(int i);
	void SetSendOutOfServiceMenu(int i);
	void SetRepeatEventListMenu();	// menu setting read from app
	afx_msg void OnPrioritylevel1();
	afx_msg void OnPrioritylevel2();
	afx_msg void OnPrioritylevel3();
	afx_msg void OnPrioritylevel4();
	afx_msg void OnPrioritylevel5();
	afx_msg void OnPrioritylevel6();
	afx_msg void OnPrioritylevel7();
	afx_msg void OnPrioritylevel8();
	afx_msg void OnPrioritylevel9();
	afx_msg void OnPrioritylevel10();
	afx_msg void OnPrioritylevel11();
	afx_msg void OnPrioritylevel12();
	afx_msg void OnPrioritylevel13();
	afx_msg void OnPrioritylevel14();
	afx_msg void OnPrioritylevel15();
	afx_msg void OnPrioritylevel16();
	afx_msg void OnSendoutofserviceAi();
	afx_msg void OnSendoutofserviceAo();
	afx_msg void OnSendoutofserviceAv();
	afx_msg void OnSendoutofserviceBi();
	afx_msg void OnSendoutofserviceBo();
	afx_msg void OnSendoutofserviceBv();
	afx_msg void OnSendoutofserviceMsi();
	afx_msg void OnSendoutofserviceMso();
	afx_msg void OnSendoutofserviceMsv();
	afx_msg void OnRuntimeoptionsRepeateventlist();
	afx_msg void OnFileAbout();
	afx_msg void OnClose();
	afx_msg void OnDropFiles(HDROP hDropInfo);

	CButton m_debug_test_data;
	afx_msg void OnBnClickedDebugTestData();
	afx_msg void OnBnClickedSendData();
	afx_msg void OnRuntimeoptionsDisplayvariables();
};
