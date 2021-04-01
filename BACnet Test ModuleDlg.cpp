// MAG TODO NOTE FOR MONDAY- the BTM works on XP, the problem must be with the AFDD dll

// BACnet Test ModuleDlg.cpp : implementation file
//

#include "stdafx.h"
#include "BACnet Test Module.h"
#include "BACnet Test ModuleDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CAboutDlg dialog used for App About

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// Dialog Data
	enum { IDD = IDD_ABOUTBOX };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CBACnetTestModuleDlg dialog

CBACnetTestModuleDlg::CBACnetTestModuleDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CBACnetTestModuleDlg::IDD, pParent)
//	, m_linespin(0)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void 
CBACnetTestModuleDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_DATALIST, m_datalist);
	DDX_Control(pDX, IDC_STATUS, m_status);
	DDX_Control(pDX, IDC_START, m_start);
	DDX_Control(pDX, IDC_DATETIME, m_datetime_display);
	DDX_Control(pDX, IDC_ADDEVENT, m_AddEvent);
	DDX_Control(pDX, IDC_RESETTIMES, m_ResetTimes);
	DDX_Control(pDX, IDC_LINESPIN, m_linespin);
	DDX_Control(pDX, IDC_SETSAVEFILE, m_setsavefile);
	DDX_Control(pDX, IDC_SETSAVEFILE2, m_netscan);
	DDX_Control(pDX, IDC_COMPILE_TIMESTAMP, m_compile_time);
	DDX_Control(pDX, IDC_DEBUG_TEST_DATA, m_debug_test_data);
}

BEGIN_MESSAGE_MAP(CBACnetTestModuleDlg, CDialog)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_START, &CBACnetTestModuleDlg::OnBnClickedStart)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_RESETTIMES, &CBACnetTestModuleDlg::OnBnClickedResettimes)
	ON_BN_CLICKED(IDC_ADDEVENT, &CBACnetTestModuleDlg::OnBnClickedAddevent)
	ON_NOTIFY(UDN_DELTAPOS, IDC_LINESPIN, &CBACnetTestModuleDlg::OnDeltaposLinespin)
	ON_COMMAND(ID_FILE_SAVETOFILE, &CBACnetTestModuleDlg::OnFileSavetofile)
	ON_COMMAND(ID_FILE_READFROMFILE, &CBACnetTestModuleDlg::OnFileReadfromfile)
	ON_BN_CLICKED(IDC_SETSAVEFILE, &CBACnetTestModuleDlg::OnBnClickedSetsavefile)
	ON_BN_CLICKED(IDOK, &CBACnetTestModuleDlg::OnBnClickedOk)
	ON_WM_KEYDOWN()
	ON_BN_CLICKED(IDC_SETSAVEFILE2, &CBACnetTestModuleDlg::OnBnClickedSetsavefile2)
	ON_COMMAND(ID_FILE_RESETVALUES, &CBACnetTestModuleDlg::OnFileResetvalues)
	ON_COMMAND(ID_RUNTIMEOPTIONS_SENDOUTOFSERVICE, &CBACnetTestModuleDlg::OnRuntimeoptionsSendoutofservice)
	ON_COMMAND(ID_PRIORITYLEVEL_1, &CBACnetTestModuleDlg::OnPrioritylevel1)
	ON_COMMAND(ID_PRIORITYLEVEL_2, &CBACnetTestModuleDlg::OnPrioritylevel2)
	ON_COMMAND(ID_PRIORITYLEVEL_3, &CBACnetTestModuleDlg::OnPrioritylevel3)
	ON_COMMAND(ID_PRIORITYLEVEL_4, &CBACnetTestModuleDlg::OnPrioritylevel4)
	ON_COMMAND(ID_PRIORITYLEVEL_5, &CBACnetTestModuleDlg::OnPrioritylevel5)
	ON_COMMAND(ID_PRIORITYLEVEL_6, &CBACnetTestModuleDlg::OnPrioritylevel6)
	ON_COMMAND(ID_PRIORITYLEVEL_7, &CBACnetTestModuleDlg::OnPrioritylevel7)
	ON_COMMAND(ID_PRIORITYLEVEL_8, &CBACnetTestModuleDlg::OnPrioritylevel8)
	ON_COMMAND(ID_PRIORITYLEVEL_9, &CBACnetTestModuleDlg::OnPrioritylevel9)
	ON_COMMAND(ID_PRIORITYLEVEL_10, &CBACnetTestModuleDlg::OnPrioritylevel10)
	ON_COMMAND(ID_PRIORITYLEVEL_11, &CBACnetTestModuleDlg::OnPrioritylevel11)
	ON_COMMAND(ID_PRIORITYLEVEL_12, &CBACnetTestModuleDlg::OnPrioritylevel12)
	ON_COMMAND(ID_PRIORITYLEVEL_13, &CBACnetTestModuleDlg::OnPrioritylevel13)
	ON_COMMAND(ID_PRIORITYLEVEL_14, &CBACnetTestModuleDlg::OnPrioritylevel14)
	ON_COMMAND(ID_PRIORITYLEVEL_15, &CBACnetTestModuleDlg::OnPrioritylevel15)
	ON_COMMAND(ID_PRIORITYLEVEL_16, &CBACnetTestModuleDlg::OnPrioritylevel16)
	ON_COMMAND(ID_SENDOUTOFSERVICE_AI, &CBACnetTestModuleDlg::OnSendoutofserviceAi)
	ON_COMMAND(ID_SENDOUTOFSERVICE_AO, &CBACnetTestModuleDlg::OnSendoutofserviceAo)
	ON_COMMAND(ID_SENDOUTOFSERVICE_AV, &CBACnetTestModuleDlg::OnSendoutofserviceAv)
	ON_COMMAND(ID_SENDOUTOFSERVICE_BI, &CBACnetTestModuleDlg::OnSendoutofserviceBi)
	ON_COMMAND(ID_SENDOUTOFSERVICE_BO, &CBACnetTestModuleDlg::OnSendoutofserviceBo)
	ON_COMMAND(ID_SENDOUTOFSERVICE_BV, &CBACnetTestModuleDlg::OnSendoutofserviceBv)
	ON_COMMAND(ID_SENDOUTOFSERVICE_MSI, &CBACnetTestModuleDlg::OnSendoutofserviceMsi)
	ON_COMMAND(ID_SENDOUTOFSERVICE_MSO, &CBACnetTestModuleDlg::OnSendoutofserviceMso)
	ON_COMMAND(ID_SENDOUTOFSERVICE_MSV, &CBACnetTestModuleDlg::OnSendoutofserviceMsv)
	ON_COMMAND(ID_RUNTIMEOPTIONS_REPEATEVENTLIST, &CBACnetTestModuleDlg::OnRuntimeoptionsRepeateventlist)
	ON_COMMAND(ID_FILE_ABOUT, &CBACnetTestModuleDlg::OnFileAbout)
	ON_WM_DROPFILES()
	ON_WM_CLOSE()
	ON_BN_CLICKED(IDC_DEBUG_TEST_DATA, &CBACnetTestModuleDlg::OnBnClickedDebugTestData)
	ON_BN_CLICKED(IDC_SEND_DATA, &CBACnetTestModuleDlg::OnBnClickedSendData)
	ON_COMMAND(ID_RUNTIMEOPTIONS_DISPLAYVARIABLES, &CBACnetTestModuleDlg::OnRuntimeoptionsDisplayvariables)
END_MESSAGE_MAP()


// CBACnetTestModuleDlg message handlers

BOOL 
CBACnetTestModuleDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL){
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
	//SetMenu((CMenu *)GetDlgItem(IDR_MENU1));

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	// TODO: Add extra initialization here

	CRect rc;
	CRect rc2;
	int colcount = 21;  // MAG not 21 cols, some are double or quad width
	double colw;
	CString cs1;
	CString cs2;
	CTime tnow = CTime::GetCurrentTime();
	CTimeSpan ts = tnow.GetSecond();
	tnow -= ts;  // cut off seconds

	theApp.InitIPH();

	// vars for adding devices to dialog
	char mac[20];
	char router[20];
	unsigned char routerip[20];
	unsigned char devip[20];
	char devlabel[100];  // device text label, if present
	CString ds2;

	DisplayLineStart = 0;

	this->GetWindowRect(&rc);
	colw = (rc.Width() - 14) / colcount;

	// set spinner
	rc2 = CRect(0, 335, colw, 361);
	m_linespin.MoveWindow(&rc2, 1);
	m_linespin.ShowWindow(0);

	mybtm.reserve(10);

	theApp.TRlist.reserve(10);  // 10 is just a guess, could be more or less actually used

	// NOTE- there are always 10 lines, they are not always visible depending on the number of tasks
	theApp.TRlist.push_back(TimedRequest(-1, tnow, 0, 0, 0, -999));
	for (int i = 0; i < 10; i++){
		mybtm.push_back(BTMline(i, rc.Width() - 14));
		for (unsigned int j = 0; j < theApp.BACnetList.size(); j++){

			theApp.BACnetList[j].GetIP(&devip[0]);
			theApp.BACnetList[j].GetRouterIP(&routerip[0]);
			theApp.BACnetList[j].GetMAC(mac);
			theApp.BACnetList[j].GetRouterMAC(router);
			//if (theApp.op != NULL){ fprintf(theApp.op, "   BTMline device loop MAC:'%s'(%d) RTR:'%s'(%d) IP:'%03d.%03d.%03d.%03d' RTRIP:'%03d.%03d.%03d.%03d'\n", mac, strlen(mac), router, strlen(router), devip[0], devip[1], devip[2], devip[3], routerip[0], routerip[1], routerip[2], routerip[3]); fflush(theApp.op); }
			if (devip[0] > 0)  // if the device has an IP address, so does the router
			{
				if (router[0] > 0){
					ds2.Format(L"%03d.%03d.%03d.%03d / %03d.%03d.%03d.%03d", devip[0], devip[1], devip[2], devip[3], routerip[0], routerip[1], routerip[2], routerip[3]);
				}
				else {  // no router
					ds2.Format(L"%03d.%03d.%03d.%03d", devip[0], devip[1], devip[2], devip[3]);
				}
			} else if (routerip[0] > 0)  // router IP, device MAC
			{
				ds2 = mac;
				ds2 += " / " + routerip[0], routerip[1], routerip[2], routerip[3];
			} else {	// device and router use MAC
				ds2 = mac;
				if (strlen(router) > 0){
					ds2 += " / ";
					ds2 += router;
				} //else {
			}
			mybtm[i].AddDevice(ds2);
		}
	}
	mybtm[0].SetVisible(1);
	for (int i = 1; i < 10; i++) mybtm[i].SetVisible(0);

	m_datalist.SetExtendedStyle(LVS_EX_GRIDLINES || LVS_EX_FULLROWSELECT);
	m_datalist.SetWindowPos(&wndTop, 0, 50, rc.Width() - 14, 24, SWP_SHOWWINDOW);
	m_datalist.InsertColumn(0, L"Line", LVCFMT_LEFT,colw);
	m_datalist.InsertColumn(1, L"Date", LVCFMT_LEFT, 2*colw);
	m_datalist.InsertColumn(2, L"Time", LVCFMT_LEFT, 2*colw);
	//m_datalist.InsertColumn(3, L"Minute", LVCFMT_LEFT, colw*2);
	m_datalist.InsertColumn(3, L"Action", LVCFMT_LEFT, colw * 2);
	m_datalist.InsertColumn(4, L"Device (address/router)", LVCFMT_LEFT, colw * 4);
	m_datalist.InsertColumn(5, L"BACnet Object", LVCFMT_LEFT, colw * 2);
	m_datalist.InsertColumn(6, L"Instance", LVCFMT_LEFT, colw * 2);
	//m_datalist.InsertColum(8, L"Action", LVCFMT_LEFT, colw * 2);
	m_datalist.InsertColumn(7, L"Value", LVCFMT_LEFT, colw * 2);
	m_datalist.InsertColumn(8, L"Comment", LVCFMT_LEFT, colw * 4);
	//m_datalist.InsertItem(0, L"1");

	m_status.AddString(L"Functional Performance Test Module v1.0");		// NOTE version
	m_status.AddString(L"Startup complete.");
#ifdef USEAFDD
	cs1.Format(L"AFDD Mode- Use 'File->Open Event File' file to start data collection and transfer.");
#else
	//cs1.Format(L"Initial network scan: found %d BACnet devices.", theApp.BACnetList.size());
	cs1.Format(L"Click the 'Net Scan' button to initiate a network scan.");
#endif

	m_status.AddString(cs1);

#ifdef USEAFDD
	// hide command buttons not used in this mode
	m_start.ShowWindow(0);
	m_AddEvent.ShowWindow(0);
	m_ResetTimes.ShowWindow(0);
	m_setsavefile.ShowWindow(0);
	m_netscan.ShowWindow(0);

	CMenu* mmenu = GetMenu();
	CMenu* submenu = mmenu->GetSubMenu(0);
	submenu->EnableMenuItem(ID_FILE_SAVETOFILE, MF_BYCOMMAND | MF_DISABLED | MF_GRAYED);
#else	// only show list of found devices for HVAC-Cx mode
	for (unsigned int i = 0; i < theApp.BACnetList.size(); i++){
		theApp.BACnetList[i].GetIP(&devip[0]);
		theApp.BACnetList[i].GetRouterIP(&routerip[0]);
		theApp.BACnetList[i].GetMAC(mac);
		theApp.BACnetList[i].GetRouterMAC(router);
		//-> print MAC as chars for testing
		//if (theApp.op != NULL){ fprintf(theApp.op, "   OnInitDialog loop step 2\n"); fflush(theApp.op); }
		//if (theApp.op != NULL){ fprintf(theApp.op, "   OnInitDialog loop MAC : '%s'\n",mac); fflush(theApp.op); }
		//if (theApp.op != NULL){ fprintf(theApp.op, "   OnInitDialog loop RTR : '%s'\n", router); fflush(theApp.op); }
		if (devip[0] > 0)  // if the device has an IP address, so does the router
		{
			//if (theApp.op != NULL){ fprintf(theApp.op, "   OnInitDialog loop Address 1\n"); fflush(theApp.op);}
			cs1.Format(L"%d IP: %03d.%03d.%03d.%03d RTR: %03d.%03d.%03d.%03d", i, devip[0], devip[1], devip[2], devip[3], routerip[0], routerip[1], routerip[2], routerip[3]);
		} else if (routerip[0] > 0)  // router IP, device MAC
		{
			//if (theApp.op != NULL){ fprintf(theApp.op, "   OnInitDialog loop Address 2\n"); fflush(theApp.op); }
			//cs1.Format(L"%d MAC: %ls RTR: %03d.%03d.%03d.%03d", i, mac, routerip[0], routerip[1], routerip[2], routerip[3]);
			cs1.Format(L"%d MAC: ", i);
			cs1 += mac;
			cs2.Format(L" RTR: %03d.%03d.%03d.%03d",routerip[0], routerip[1], routerip[2], routerip[3]);
			cs1 += cs2;
		} else if (strlen(router) > 0){	// device and router use MAC
			//if (theApp.op != NULL){ fprintf(theApp.op, "   OnInitDialog loop Address 3\n"); fflush(theApp.op); }
			//cs1.Format(L"%d  MAC: %ls RTR: %ls",i, mac, router);
			cs1.Format(L"%d  MAC: ", i);
			cs1 += mac;
			cs2.Format(L" RTR: ");
			cs1 += cs2;
			cs1 += router;

		} else {  // just a lonely MAC address
			//cs1.Format(L"%dc: %02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x",i, mac[0], mac[1], mac[2], mac[3], mac[4], mac[5], mac[6], mac[7], mac[8], mac[9], mac[10], mac[11]);
			//cs1.Format(L"%dc: %x%x:%x%x:%x%x:%x%x:%x%x:%x%x", i, mac[0]>>4, mac[0]&8, mac[1]>>4, mac[1]&8, mac[2]>>4, mac[2]&8, mac[3]>>4, mac[3]&8, mac[4]>>4, mac[4]&8, mac[5]>>4, mac[5]&8);
			//cs1.Format(_T("%s"), mac);
			//if (theApp.op != NULL){ fprintf(theApp.op, "   OnInitDialog loop Address 4\n"); fflush(theApp.op); }
			cs1.Format(L"%d MAC: ", i);
			cs1 += mac;
		}
		//if (theApp.op != NULL){
			//fprintf(theApp.op, "   OnInitDialog loop step 3\n");
			//fprintf(theApp.op, "   Printing Address: %s\n", cs1);
			//fflush(theApp.op);
		//}
		theApp.BACnetList[i].GetDeviceLabel(devlabel);
		if (strlen(devlabel) > 0){
			cs1 += "(";
			cs1 += devlabel;
			cs1 += ")";
		}
		m_status.AddString(cs1);

	}
#endif

	// MAG 160712 set up compile time display
	sprintf_s(devlabel, 100, "Version: %s %s", __DATE__, __TIME__);
	cs1 = devlabel;
	m_compile_time.SetWindowText(cs1);

	SetTimer(1, 1000, NULL);
	
	return TRUE;  // return TRUE  unless you set the focus to a control
}

void 
CBACnetTestModuleDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);// MAG 161006 changed from CDialogEX
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void
CBACnetTestModuleDlg::OnPaint()
{
	if (IsIconic()){
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	} else {
		CDialog::OnPaint();  // MAG 161006 changed from CDialogEX
	}
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR 
CBACnetTestModuleDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

/*void CBACnetTestModuleDlg::OnBnClickedLaunch()
{
	// TODO: Add your control notification handler code here
}*/

void 
CBACnetTestModuleDlg::OnBnClickedStart()
{
	// TODO: Add your control notification handler code here
	int i;
	int mc;

	tnow = CTime::GetCurrentTime();  // this is used for multiple events
	mc = theApp.TRlist.size();
	if (mc > 10) mc = 10;

	if (theApp.LaunchState == 0){
		for (i = 0; i < mc; i++){
			mybtm[i].SetStart();
		}
		m_start.SetWindowText(L"Stop");
		theApp.LaunchState = 1;
		//SetTimer((UINT)2, 1000, NULL);
		SetTimer(4, (60 - tnow.GetSecond()) * 1000, NULL);	// set timer to start at next minute
		m_status.AddString(L"Timed job started.");
		m_AddEvent.EnableWindow(0);
		m_ResetTimes.EnableWindow(0);
	} else {
		for (i = 0; i < mc; i++){
			mybtm[i].SetStop();
		}
		m_start.SetWindowText(L"Start");
		theApp.LaunchState = 0;
		KillTimer(2);
		KillTimer(4);
		m_status.AddString(L"Timed job stopped.");
		m_AddEvent.EnableWindow(1);
		m_ResetTimes.EnableWindow(1);
	}

	return;
}


void 
CBACnetTestModuleDlg::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: Add your message handler code here and/or call default

	tnow = CTime::GetCurrentTime();  // this is used for multiple events
	unsigned int i;
	int tpast;

	switch(nIDEvent){
		case 1: // timer update
			timestring = tnow.Format(_T("%m/%d/%Y, %H:%M:%S"));
			m_datetime_display.SetWindowText(timestring);
			//MessageBeep(0x00000030L);   // Windows question sound.
			break;
		case 4: // start timer 2 on the minute
			KillTimer(4);
			if (tnow.GetSecond() != 0)// align with minute
			{
				i = 60 - tnow.GetSecond();
				SetTimer(4, i * 1000,NULL);
			} else {
				SetTimer(2, 60000,NULL);
			}
			// allow to fall through to case 2
		case 2:
			if (tnow.GetSecond() != 0){  // try to re-align with minute, collect data now anyway
				KillTimer(2);
				SetTimer(4, 1000*(60 - tnow.GetSecond()), NULL);
			}
			m_status.AddString(L"Checking timers...");
			tpast = 0;
			for (i = 0; i < theApp.TRlist.size(); i++){
				if (tnow == theApp.TRlist[i].GetEventTime()){
					timestring.Format(L"Start timed action %d", i);
					m_status.AddString(timestring);
					theApp.RunRequest(i);
					tpast++;

					// MAG 191002 add these lines to update the display position
					//DisplayLineStart = i;
					UpdateEvents();
				}
				if (tnow > theApp.TRlist[i].GetEventTime()) tpast++;
			}
#ifdef USEAFDD
			if (tpast == theApp.TRlist.size()){
				if ((theApp.TRlistRepeat > 0) && (theApp.TRlist[0].GetEventTime() < tnow)){  // whoops, went past list w/o resetting
					theApp.ResetDelay(theApp.TRlistRepeat);
				}
			}
			// MAG NOTE- moved to App->
			//OnBnClickedResettimes();  // advance all timers to next minute
			//theApp.SendDataAFDD();
#else
			if (tpast == theApp.TRlist.size()){
				OnBnClickedStart();  // stop timers
				m_status.AddString(L"Timers stopped- past all events.");
				if (theApp.TRlistRepeat == 1){
					theApp.ResetDelay(theApp.TRlistRepeat);
					OnBnClickedStart();
				}
			}
#endif			
			break;
		/*case 3:  // Check for BACnet devices
		// MAG NOTE- DO NOT PUT COMMANDS LIKE THIS ON A TIMER
			if (tnow.GetSecond() == 0)
				break;
			theApp.UpdateBACnetDevices();
			UpdateDevices();
			break;*/
	}

	CDialog::OnTimer(nIDEvent); // MAG 161006 changed from CDialogEX

	return;
}

void 
CBACnetTestModuleDlg::OnBnClickedResettimes()
{
	// TODO: Add your control notification handler code here
	CTime		tnow = CTime::GetCurrentTime();
	CTime		tstart;	// original start time
	CTimeSpan	ts(0,0,1,0);  // set to 1 minute
	unsigned int	i;

	tnow += ts;
	ts = tnow.GetSecond();
	tnow -= ts;
	if (theApp.TRlist.size() == 1){
		theApp.TRlist[0].SetEventTime(tnow);
		UpdateEvents();
		//mybtm[0].SetActivationTime(tnow);
		return;
	}
	tstart = theApp.TRlist[0].GetEventTime();
	theApp.TRlist[0].SetEventTime(tnow);
	mybtm[0].SetActivationTime(tnow);
	for (i = 1; i < theApp.TRlist.size(); i++){
		ts = theApp.TRlist[i].GetEventTime() - tstart;
		theApp.TRlist[i].SetEventTime(tnow + ts);
	}
	UpdateEvents();

	return;
}

void 
CBACnetTestModuleDlg::OnBnClickedAddevent()
{
	// TODO: Add your control notification handler code here
	int initSize = theApp.TRlist.size();
	CString cs;
	CTime evtime = CTime::GetCurrentTime();
	if (theApp.TRlist.size() > 0) evtime = theApp.TRlist[theApp.TRlist.size() - 1].GetEventTime();
	//theApp.TRlist.push_back(TimedRequest(-1, theApp.TRlist[theApp.TRlist.size() - 1].GetEventTime(), 0, 0, 0, -999));
	theApp.TRlist.push_back(TimedRequest(-1, evtime, 0, 0, 0, -999));
	if (initSize < theApp.TRlist.size()){
		cs.Format(L"A new event has been added to the event list.  There are now %d events.", theApp.TRlist.size());
	} else {
		cs.Format(L"There was a problem adding a new event to the event list.  There remains %d events.", theApp.TRlist.size());
	}
	m_status.AddString(cs);
	DisplayLineStart = theApp.TRlist.size() - 10;
	if (DisplayLineStart < 0) DisplayLineStart = 0;
	UpdateEvents();
}

// Updates the display of BTMlines
int
CBACnetTestModuleDlg::UpdateEvents()
{
	int i;
	int j;

	j = theApp.TRlist.size();
	if (j > 10) m_linespin.ShowWindow(1);
	else m_linespin.ShowWindow(0);

	if (j > 10) j = 10;

	for (i = 0; i < j; i++){
		mybtm[i].DisplayLine(i+DisplayLineStart);
	}
	for ( i = j; i < 10; i++){
		mybtm[i].SetVisible(0);
	}

	return 0;
}

void 
CBACnetTestModuleDlg::UpdateDevices()
{
	/*CRect rc;
	int colcount = 21;  // MAG not 21 cols, some are double or quad width
	double colw;
	CString cs1;
	CTime tnow = CTime::GetCurrentTime();
	CTimeSpan ts = tnow.GetSecond();
	tnow -= ts;  // cut off seconds*/

	// vars for adding devices to dialog
	char mac[20];
	char router[20];
	int snet;
	unsigned char routerip[20];
	unsigned char devip[20];
	CString ds2;
	int i;
	int sdev;  // starting device
	char devlabel[100];

	sdev = mybtm[0].GetDeviceCount();
	for (unsigned int j = sdev; j < theApp.BACnetList.size(); j++){
		theApp.BACnetList[j].GetIP(&devip[0]);
		theApp.BACnetList[j].GetRouterIP(&routerip[0]);
		theApp.BACnetList[j].GetMAC(mac);
		theApp.BACnetList[j].GetRouterMAC(router);
		snet = theApp.BACnetList[j].GetNet();
		//if (theApp.op != NULL){ fprintf(theApp.op, "   BTMline device loop MAC:'%s'(%d) RTR:'%s'(%d) IP:'%03d.%03d.%03d.%03d' RTRIP:'%03d.%03d.%03d.%03d'\n", mac, strlen(mac), router, strlen(router), devip[0], devip[1], devip[2], devip[3], routerip[0], routerip[1], routerip[2], routerip[3]); fflush(theApp.op); }
		if (devip[0] > 0){  // if the device has an IP address, so does the router
			if (router[0] > 0){
				//ds2.Format(L"%03d.%03d.%03d.%03d / %03d.%03d.%03d.%03d", devip[0], devip[1], devip[2], devip[3], routerip[0], routerip[1], routerip[2], routerip[3]);
				ds2.Format(L"%03d.%03d.%03d.%03d / net %d / %03d.%03d.%03d.%03d", devip[0], devip[1], devip[2], devip[3], snet, routerip[0], routerip[1], routerip[2], routerip[3]);
			} else {  // no router
				ds2.Format(L"%03d.%03d.%03d.%03d", devip[0], devip[1], devip[2], devip[3]);
			}
		} else if (routerip[0] > 0){  // router IP, device MAC
			ds2.Format(L"%S / net %d / %03d.%03d.%03d.%03d", mac, snet, routerip[0], routerip[1], routerip[2], routerip[3]);
			//ds2 = mac;
			//ds2 += " / net ", snet;
			//ds2 += " / " + routerip[0], routerip[1], routerip[2], routerip[3];
		} else {	// device and router use MAC
			ds2.Format(L"%S / net %d / %S", mac, snet, router);
			//ds2 = mac;
			//if (strlen(router) > 0){
			//	ds2 += " / net ", snet;
			//	ds2 += " / ";
			//	ds2 += router;
			//} //else {
		}

		theApp.BACnetList[j].GetDeviceLabel(devlabel);
		if (strlen(devlabel) > 0){
			ds2 += "(";
			ds2 += devlabel;
			ds2 += ")";
		}

		// add to all device combo boxes
		for (i = 0; i < 10; i++){
			mybtm[i].AddDevice(ds2);
		}
	}

	return;
}


void
CBACnetTestModuleDlg::OnDeltaposLinespin(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: Add your control notification handler code here
	// pNMUpDown->iDelta == -1 for click up, 1 for click down
	*pResult = 0;
	int trs;

	trs = theApp.TRlist.size();
	if (pNMUpDown->iDelta == -1){  // show higher numbers
		if (DisplayLineStart < trs - 10) DisplayLineStart++;
	} else {
		if (DisplayLineStart > 0) DisplayLineStart--;
	}
	UpdateEvents();

	return;
}

void
CBACnetTestModuleDlg::OnFileSavetofile()
{
	// TODO: Add your command handler code here
	// new sample code
	OPENFILENAME ofn;       // common dialog box structure
	TCHAR szFile[260];       // buffer for file name
	HWND hwnd;              // owner window
	//HANDLE hf;              // file handle

	hwnd = NULL;// MAG added
	// Initialize OPENFILENAME
	ZeroMemory(&ofn, sizeof(ofn));
	ofn.lStructSize = sizeof(ofn);
	ofn.hwndOwner = hwnd;
	ofn.lpstrFile = szFile;
	// Set lpstrFile[0] to '\0' so that GetOpenFileName does not 
	// use the contents of szFile to initialize itself.
	ofn.lpstrFile[0] = '\0';
	ofn.nMaxFile = sizeof(szFile);
	//ofn.lpstrFilter = _T("All\0*.*\0XML\0*.XML\0");
	ofn.lpstrFilter = _T("XML\0*.XML\0");
	ofn.nFilterIndex = 1;
	ofn.lpstrFileTitle = NULL;
	ofn.nMaxFileTitle = 0;
	ofn.lpstrInitialDir = NULL;
	ofn.Flags = OFN_OVERWRITEPROMPT;
	try{
		if (GetSaveFileName(&ofn) == TRUE){

			CString pathName = ofn.lpstrFile;
			BSTR b;
			char *p;
			b = pathName.AllocSysString();
			p = _com_util::ConvertBSTRToString(b);

			if (theApp.SaveToFile(p) == EXIT_SUCCESS){
				m_status.AddString(L"Config saved to file:");
				m_status.AddString(b);
			}
			else {
				m_status.AddString(L"Error saving config file.");
			}
			::SysFreeString(b);
			delete[] p;
		}
	}
	catch (...){
		m_status.AddString(L"Problem opening save file dialog- try again.");
	}

	return;
}

void 
CBACnetTestModuleDlg::OnFileReadfromfile()
{
	// TODO: Add your command handler code here

	// new sample code
	OPENFILENAME ofn;       // common dialog box structure
	TCHAR szFile[260];       // buffer for file name
	HWND hwnd;              // owner window
	//HANDLE hf;              // file handle

	hwnd = NULL;// MAG added
	// Initialize OPENFILENAME
	ZeroMemory(&ofn, sizeof(ofn));
	ofn.lStructSize = sizeof(ofn);
	ofn.hwndOwner = hwnd;
	ofn.lpstrFile = szFile;
	// Set lpstrFile[0] to '\0' so that GetOpenFileName does not 
	// use the contents of szFile to initialize itself.
	ofn.lpstrFile[0] = '\0';
	ofn.nMaxFile = sizeof(szFile);
	//ofn.lpstrFilter = _T("All\0*.*\0XML\0*.XML\0");
	ofn.lpstrFilter = _T("XML\0*.XML\0");
	ofn.nFilterIndex = 1;
	ofn.lpstrFileTitle = NULL;
	ofn.nMaxFileTitle = 0;
	ofn.lpstrInitialDir = NULL;
	ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;
	
	try{
		if (GetOpenFileName(&ofn) == TRUE){
			CString pathName = ofn.lpstrFile;
			BSTR b;
			char *p;
			b = pathName.AllocSysString();
			p = _com_util::ConvertBSTRToString(b);
			if (theApp.ReadFromFile(p) == 1){
				//m_status.AddString(L"Config read from file:");
				//m_status.AddString(b);
			} else {
				m_status.AddString(L"Error reading config file.");
			}
			::SysFreeString(b);
			delete[] p;
		}
	} 
	catch (...){
		m_status.AddString(L"Problem opening read file dialog- try again.");
	}

	return;
}


void 
CBACnetTestModuleDlg::OnBnClickedSetsavefile()
{
	// TODO: Add your control notification handler code here
	// new sample code
	OPENFILENAME ofn;       // common dialog box structure
	TCHAR szFile[260];       // buffer for file name
	HWND hwnd;              // owner window
	//HANDLE hf;              // file handle

	hwnd = NULL;// MAG added
	// Initialize OPENFILENAME
	ZeroMemory(&ofn, sizeof(ofn));
	ofn.lStructSize = sizeof(ofn);
	ofn.hwndOwner = hwnd;
	ofn.lpstrFile = szFile;
	// Set lpstrFile[0] to '\0' so that GetOpenFileName does not 
	// use the contents of szFile to initialize itself.
	ofn.lpstrFile[0] = '\0';
	ofn.nMaxFile = sizeof(szFile);
	//ofn.lpstrFilter = _T("All\0*.*\0XML\0*.XML\0");
	ofn.lpstrFilter = _T("TXT\0*.TXT\0");
	ofn.nFilterIndex = 1;
	ofn.lpstrFileTitle = NULL;
	ofn.nMaxFileTitle = 0;
	ofn.lpstrInitialDir = NULL;
	ofn.Flags = OFN_OVERWRITEPROMPT | OFN_CREATEPROMPT;
	if (GetOpenFileName(&ofn) == TRUE){
		CString pathName = ofn.lpstrFile;
		BSTR b;
		char *p;
		b = pathName.AllocSysString();
		p = _com_util::ConvertBSTRToString(b);

		theApp.SetEventSavefile(p);

		::SysFreeString(b);
		delete[] p;
	}

	return;
}

void 
CBACnetTestModuleDlg::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here
	// NOTE parallel code in OnClose
	CString cs1("Do you want to exit the FPTM?");
	int i = AfxMessageBox(cs1, MB_YESNO);
	if (i != 6) return;
	CDialog::OnOK();// MAG 161006 changed from CDialogEX

	return;
}

int 
CBACnetTestModuleDlg::PreTranslateMessage(MSG *pMsg){
	if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_ESCAPE){
		OnBnClickedOk();
		return 0;
	}

	return CDialog::PreTranslateMessage(pMsg);
}

/*void CBACnetTestModuleDlg::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: Add your message handler code here and/or call default
	int i=1;
	CDialogEx::OnKeyDown(nChar, nRepCnt, nFlags);
}*/

// Net Scan
void
CBACnetTestModuleDlg::OnBnClickedSetsavefile2()
{
	// TODO: Add your control notification handler code here
	theApp.UpdateBACnetDevices();
	UpdateDevices();

	return;
}

// MAG 160705 add this function
// Purpose: to send a reset to all overwritten values
// Note: sends to read and write labelled values, in case one was written then changed to write
// Note: individual points are also reset when manually deleted.
void 
CBACnetTestModuleDlg::OnFileResetvalues()
{
	// TODO: Add your command handler code here
	m_status.AddString(L"Resetting all values in event list to controller default.");
	for (size_t i = 0; i < theApp.TRlist.size(); i++){
		theApp.RunReset(i);
	}
}


void 
CBACnetTestModuleDlg::OnRuntimeoptionsSendoutofservice()
{
	// TODO: Add your command handler code here
	//CMenu* mmenu = GetMenu();
	//CMenu* submenu = mmenu->GetSubMenu(1); 
	//UINT state = submenu->GetMenuState(ID_RUNTIMEOPTIONS_SENDOUTOFSERVICE, MF_BYCOMMAND);
	//if (state & MF_CHECKED)
	//	submenu->CheckMenuItem(ID_RUNTIMEOPTIONS_SENDOUTOFSERVICE, MF_UNCHECKED | MF_BYCOMMAND);
	//else
	//	submenu->CheckMenuItem(ID_RUNTIMEOPTIONS_SENDOUTOFSERVICE, MF_CHECKED | MF_BYCOMMAND);
	//theApp.SetSendOutOfService();

}

void 
CBACnetTestModuleDlg::SetPriorityLevelMenu(int newLevel)
{
	CStringW cs1;

	CMenu *tlm = GetMenu();		// gets the menu bar
	CMenu *settings = tlm->GetSubMenu(1);	// settings pulldown
	CMenu *setpl = settings->GetSubMenu(1);	// priority level line
	int prLevel = theApp.GetWritePriorityLevel();	// previous priority level
	
	setpl->CheckMenuItem(ID_PRIORITYLEVEL_1+(prLevel-1), MF_UNCHECKED | MF_BYCOMMAND);
	setpl->CheckMenuItem(ID_PRIORITYLEVEL_1 + (newLevel - 1), MF_CHECKED | MF_BYCOMMAND);
	theApp.SetWritePriorityLevel(newLevel);

	cs1.Format(L"Settings change: Set write priority level from %d to %d.", prLevel, newLevel);
	m_status.AddString(cs1);

	return;
}

void 
CBACnetTestModuleDlg::OnPrioritylevel1()
{
	// TODO: Add your command handler code here
	SetPriorityLevelMenu(1);
}


void 
CBACnetTestModuleDlg::OnPrioritylevel2()
{
	// TODO: Add your command handler code here
	SetPriorityLevelMenu(2);
}


void 
CBACnetTestModuleDlg::OnPrioritylevel3()
{
	// TODO: Add your command handler code here
	SetPriorityLevelMenu(3);
}


void 
CBACnetTestModuleDlg::OnPrioritylevel4()
{
	// TODO: Add your command handler code here
	SetPriorityLevelMenu(4);
}


void 
CBACnetTestModuleDlg::OnPrioritylevel5()
{
	// TODO: Add your command handler code here
	SetPriorityLevelMenu(5);
}


void 
CBACnetTestModuleDlg::OnPrioritylevel6()
{
	// TODO: Add your command handler code here
	SetPriorityLevelMenu(6);
}


void 
CBACnetTestModuleDlg::OnPrioritylevel7()
{
	// TODO: Add your command handler code here
	SetPriorityLevelMenu(7);
}


void 
CBACnetTestModuleDlg::OnPrioritylevel8()
{
	// TODO: Add your command handler code here
	SetPriorityLevelMenu(8);
}


void
CBACnetTestModuleDlg::OnPrioritylevel9()
{
	// TODO: Add your command handler code here
	SetPriorityLevelMenu(9);
}


void 
CBACnetTestModuleDlg::OnPrioritylevel10()
{
	// TODO: Add your command handler code here
	SetPriorityLevelMenu(10);
}


void 
CBACnetTestModuleDlg::OnPrioritylevel11()
{
	// TODO: Add your command handler code here
	SetPriorityLevelMenu(11);
}


void
CBACnetTestModuleDlg::OnPrioritylevel12()
{
	// TODO: Add your command handler code here
	SetPriorityLevelMenu(12);
}


void
CBACnetTestModuleDlg::OnPrioritylevel13()
{
	// TODO: Add your command handler code here
	SetPriorityLevelMenu(13);
}


void
CBACnetTestModuleDlg::OnPrioritylevel14()
{
	// TODO: Add your command handler code here
	SetPriorityLevelMenu(14);
}


void
CBACnetTestModuleDlg::OnPrioritylevel15()
{
	// TODO: Add your command handler code here
	SetPriorityLevelMenu(15);
}


void
CBACnetTestModuleDlg::OnPrioritylevel16()
{
	// TODO: Add your command handler code here
	SetPriorityLevelMenu(16);
}


// MAG 161014 add this function to support correct menu appearance when reading settings files
// repeat event value is read from app, not from input
void
CBACnetTestModuleDlg::SetRepeatEventListMenu()
{
	CMenu* mmenu = GetMenu();
	CMenu* submenu = mmenu->GetSubMenu(1);	// Runtime Options
	//CMenu *setoos = submenu->GetSubMenu(2);	// repeat event list line
	int curval;
	//int guiid;
	CString cs1;
	//char objtype[15];

	// get current oos status
	curval = theApp.GetListRepeat();

	if (curval > 0){
		submenu->CheckMenuItem(ID_RUNTIMEOPTIONS_REPEATEVENTLIST, MF_CHECKED | MF_BYCOMMAND);
	} else {
		submenu->CheckMenuItem(ID_RUNTIMEOPTIONS_REPEATEVENTLIST, MF_UNCHECKED | MF_BYCOMMAND);
	}

	return;
}

void
CBACnetTestModuleDlg::SetSendOutOfServiceMenu(int objid)
{
	CMenu* mmenu = GetMenu();
	CMenu* submenu = mmenu->GetSubMenu(1);	// settings
	CMenu *setoos = submenu->GetSubMenu(0);	// send out of service line
	int curval;
	int guiid;
	CString cs1;
	char objtype[15];
	
	// get current oos status
	curval = theApp.GetSendOutOfService(objid);

	//write new oos status
	theApp.SetSendOutOfService(objid);
	
	// map to GUI ID
	switch (objid){
		case 0: guiid = ID_SENDOUTOFSERVICE_AI; strcpy(objtype,"AI"); break;
		case 1: guiid = ID_SENDOUTOFSERVICE_AO; strcpy(objtype,"AO"); break;
		case 2: guiid = ID_SENDOUTOFSERVICE_AV; strcpy(objtype,"AV"); break;
		case 3: guiid = ID_SENDOUTOFSERVICE_BI; strcpy(objtype,"BI"); break;
		case 4: guiid = ID_SENDOUTOFSERVICE_BO; strcpy(objtype,"BO"); break;
		case 5: guiid = ID_SENDOUTOFSERVICE_BV; strcpy(objtype,"BV"); break;
		case 13: guiid = ID_SENDOUTOFSERVICE_MSI; strcpy(objtype, "MI"); break;
		case 14: guiid = ID_SENDOUTOFSERVICE_MSO; strcpy(objtype, "MO"); break;
		case 19: guiid = ID_SENDOUTOFSERVICE_MSV; strcpy(objtype, "MV"); break;

		default: return;  // not sure what happened here
		break;
	}
	// update check marks on gui
	if (curval == 1){ // set check mark off
		setoos->CheckMenuItem(guiid, MF_UNCHECKED | MF_BYCOMMAND);
		cs1.Format(L"Settings change: Out-of-service NOT sent before write command for object %S.", objtype);
	} else {
		setoos->CheckMenuItem(guiid, MF_CHECKED | MF_BYCOMMAND);
		cs1.Format(L"Settings change: Out-of-service IS sent before write command for object %S.", objtype);
	}
	m_status.AddString(cs1);

	return;
}


void 
CBACnetTestModuleDlg::OnSendoutofserviceAi()
{
	// TODO: Add your command handler code here
	SetSendOutOfServiceMenu(0);
}


void 
CBACnetTestModuleDlg::OnSendoutofserviceAo()
{
	// TODO: Add your command handler code here
	SetSendOutOfServiceMenu(1);
}


void 
CBACnetTestModuleDlg::OnSendoutofserviceAv()
{
	// TODO: Add your command handler code here
	SetSendOutOfServiceMenu(2);
}


void
CBACnetTestModuleDlg::OnSendoutofserviceBi()
{
	// TODO: Add your command handler code here
	SetSendOutOfServiceMenu(3);
}


void
CBACnetTestModuleDlg::OnSendoutofserviceBo()
{
	// TODO: Add your command handler code here
	SetSendOutOfServiceMenu(4);
}


void
CBACnetTestModuleDlg::OnSendoutofserviceBv()
{
	// TODO: Add your command handler code here
	SetSendOutOfServiceMenu(5);
}


void 
CBACnetTestModuleDlg::OnSendoutofserviceMsi()
{
	// TODO: Add your command handler code here
	SetSendOutOfServiceMenu(13);
}


void
CBACnetTestModuleDlg::OnSendoutofserviceMso()
{
	// TODO: Add your command handler code here
	SetSendOutOfServiceMenu(14);
}


void
CBACnetTestModuleDlg::OnSendoutofserviceMsv()
{
	// TODO: Add your command handler code here
	SetSendOutOfServiceMenu(19);
}


void
CBACnetTestModuleDlg::OnRuntimeoptionsRepeateventlist()
{
	// TODO: Add your command handler code here
	CMenu* mmenu = GetMenu();
	CMenu* submenu = mmenu->GetSubMenu(1);	// settings
	CString cs1;
	//CMenu *setoos = submenu->GetSubMenu(2);	// repeat events line

	UINT state = submenu->GetMenuState(ID_RUNTIMEOPTIONS_REPEATEVENTLIST, MF_BYCOMMAND);
	if (state & MF_CHECKED){
		submenu->CheckMenuItem(ID_RUNTIMEOPTIONS_REPEATEVENTLIST, MF_UNCHECKED | MF_BYCOMMAND);
		theApp.SetListRepeat(0);
		cs1.Format(L"Settings change: Event loop WILL NOT loop.");
	} else {
		submenu->CheckMenuItem(ID_RUNTIMEOPTIONS_REPEATEVENTLIST, MF_CHECKED | MF_BYCOMMAND);
		theApp.SetListRepeat(1);
		cs1.Format(L"Settings change: Event loop WILL loop.");
	}
	m_status.AddString(cs1);

	return;
}


void
CBACnetTestModuleDlg::OnFileAbout()
{
	// TODO: Add your command handler code here
	CAboutDlg dlgAbout;
	dlgAbout.DoModal();

}


void
CBACnetTestModuleDlg::OnClose()
{
	// TODO: Add your message handler code here and/or call default
	// NOTE parallel code in OnBnClickedOk
	if (AfxMessageBox(L"Do you want to exit the FPTM?", MB_YESNO) == IDYES){
		CDialog::OnClose(); // MAG 161006 changed from CDialogEX
	} else { 
		for (size_t i = 0; i < theApp.TRlist.size(); i++){
			theApp.RunReset(i);
		}
		return;
	}
}

void
CBACnetTestModuleDlg::OnDropFiles(HDROP hDropInfo)
{
	// TODO: Add your message handler code here and/or call default
	int filecount;
	int i;
	int j;
	TCHAR filename[MAX_PATH];
	char filename2[MAX_PATH];
	//char filebuf[MAX_PATH * 2];
	//CString fb;

	//filename = &filebuf[0];
	filecount = DragQueryFile(hDropInfo, 0xFFFFFFFF, filename, MAX_PATH);
	
	for (i = 0; i < filecount; i++){
		j = DragQueryFile(hDropInfo, i, filename, MAX_PATH);

		//inReadData = 1;
		WideCharToMultiByte(CP_ACP, 0, filename, MAX_PATH, filename2, MAX_PATH,NULL,NULL);
		theApp.ReadFromFile(filename2);
		//j = ReadDataFile(filename);
		//inReadData = 0;

		//switch (j)
		//{
		//case 1: // stopReadData
		//	m_status.AddString(L"Data entry stopped by manual command.");
		//	stopReadData = 0;
		//	break;
		//case 2: // other error
		//	m_status.AddString(L"There was an error while reading data.  Please check that this is a valid data file.");
		//	break;
		//default:
		//	m_status.AddString(L"Finished reading file.");
		//	break;
		//}
	}


	CDialog::OnDropFiles(hDropInfo);
	return;
}

// MAG 170519 add function
//  Purpose: to fill TRList with data to help debug AFDD
void 
CBACnetTestModuleDlg::OnBnClickedDebugTestData()
{
	// TODO: Add your control notification handler code here
	static int cycles=0;
	while(theApp.TRlist.size() < 11){
		OnBnClickedAddevent();
	}
	// MAG currently set for Iowa terminal box C129
	theApp.TRlist[0].SetValue(2.5); // Pressure
	theApp.TRlist[1].SetValue(80 + 3*cos(cycles*5 / 6.28)); // DA Temp
	theApp.TRlist[2].SetValue(82); // DAT SP
	theApp.TRlist[3].SetValue(78 + 3 * cos(cycles * 5 / 6.28)); // Zone Temp
	theApp.TRlist[4].SetValue(70); // Htg SP
	theApp.TRlist[5].SetValue(82); // Clg SP
	theApp.TRlist[6].SetValue(75); // Box htg
	theApp.TRlist[7].SetValue(65); // Damper
	theApp.TRlist[8].SetValue(1.5); // sup flow
	theApp.TRlist[9].SetValue(1.6); // sup flow SP
	theApp.TRlist[10].SetValue(1); // occ
	UpdateEvents();
	cycles++;
}


void CBACnetTestModuleDlg::OnBnClickedSendData()
{
	// TODO: Add your control notification handler code here
#ifdef USEAFDD
	theApp.SendDataAFDD();
#endif
	OnBnClickedDebugTestData();  // updates changed values
}


void CBACnetTestModuleDlg::OnRuntimeoptionsDisplayvariables()
{
	// TODO: Add your command handler code here
	CString cs1;
	std::vector<FPvar>::iterator it;
	char lab1[50];

	if (theApp.VARlist.size() > 0) {
		for (it = theApp.VARlist.begin(); it != theApp.VARlist.end(); it++){
			it->GetLabel(lab1);
			cs1.Format(L"Variable name: '%S' : Value: %f", lab1, it->GetValue());
			m_status.AddString(cs1);
		}
	}
}
