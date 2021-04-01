
// BACnet Test Module.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "BACnet Test Module.h"
#include <direct.h>	// for _getcwd
#include <strsafe.h> // for error message code related to loading dll
#ifdef _DEBUG
#define new DEBUG_NEW
#endif
// BACnet DLL functions
namespace BACdll{
	extern "C" __declspec(dllimport) int WPCInit(void);
	extern "C" __declspec(dllimport) void WPCClose(void); 
	extern "C" __declspec(dllimport) int ReadBACnetValues(int count, int *obj, int *inst, int *prop, char **bv, int *err, DevAddr *dev, DevAddr *rtr);
	extern "C" __declspec(dllimport) int WriteBACnetValues(int count, int *obj, int *inst, int *prop, char **bv, int *err, DevAddr *dev, DevAddr *rtr);
	extern "C" __declspec(dllimport) int GetDevInfo(int maxcount, DevAddr *dev, DevAddr *rtr);
	extern "C" __declspec(dllimport) int BACnetObjectInfo(int reqObject, int reqProp, char *propName);
	extern "C" __declspec(dllimport) int GetDefaultAdapter(void);
	extern "C" __declspec(dllimport) int SetDefaultAdapter(int i);
	extern "C" __declspec(dllimport) int GetAdapterMAC(int id, unsigned char *label);
	extern "C" __declspec(dllimport) int GetAdapterIP(int id, unsigned char *label);

	extern "C"  __declspec(dllimport) void sendWhoIsUDP(void);	// for UDPIP
	extern "C"  __declspec(dllimport) int sendWhoIsB(void);		// for ethernet
	extern "C"  __declspec(dllimport) int sendWhoIs(char **mac, char **router, int *net, int *devid, int max, int low, int high);

	extern "C"  __declspec(dllexport) int readPVProperty(int count, char **mac, int *net, char **router, int *obj, int *inst, char **bv, int *fault);
	extern "C"  __declspec(dllexport) int readPVPropertyIP(int count, char **mac, unsigned char **ip, int *ipport, int *net, char **router, unsigned char **routerip, int *routerport, int *obj, int *inst, char **bv, int *fault);
	extern "C"  __declspec(dllexport) int readObjProperty(int count, char **mac, int *net, char **router, int *obj, int *inst, int *prop, int *index, char **bv, int *fault);

	extern "C"  __declspec(dllexport) int readObjPropertyIPch(char *mac, char *ip, char *ipport, char *net, char *router, char *routerip, char *routerport, char *obj, char *inst, char *prop, char *bv, char *fault);
	extern "C"  __declspec(dllexport) int readObjPropertyIP(int count, unsigned char *ip[4], int *port, int *net, char **router, int *obj, int *inst, int *prop, int *index, char **bv, int *fault);
	//extern "C"  __declspec(dllexport) int readObjPropertyBVUDPIP(int count, char **mac, unsigned char **ip, int *ipport, int *net, char **router, unsigned char **routerip, int *routerport, int *obj, int *inst, int *prop, int *index, BACvalue *bv, int *fault);
	//extern "C"  __declspec(dllimport) int readObjPropertyUDPIP(int count, char **mac, unsigned char **ip, int *ipport, int *net, char **router, unsigned char **routerip, int *routerport, int *obj, int *inst, int *prop, int *index, char **bv, int *fault);
	extern "C"  __declspec(dllexport) int readObjPropertyUDPIP(int count, char **mac, unsigned char **ip, int *ipport, int *net, char **router, unsigned char **routerip, int *routerport, int *obj, int *inst, int *prop, int *index, char **bv, int *fault);

	//?	extern "C"  __declspec(dllexport) int readObjPropertyIP(int count, unsigned char *ip[4], int *port, int *net, char **router, int *obj, int *inst, int *prop, int *index, char **bv, int *fault) {


	extern "C"  __declspec(dllexport) int writePVProperty(int count, char **mac, int *net, char **router, int *obj, int *inst, int *prty, char **bv, int *fault);
	//extern "C"  __declspec(dllexport) int writeObjPropertyIP(int count, char **mac, unsigned char **ip, int *port, int *net, char **router, unsigned char **routerip, int *routerport, int *obj, int *inst, int *prop, int *index, int *prty, BACvalue *bv, int *fault);
	extern "C"  __declspec(dllexport) int writePVPropertyIP(int count, char **mac, unsigned char **ip, int *ipport, int *net, char **router, unsigned char **routerip, int *routerport, int *obj, int *inst, int *prty, char **bv, int *fault);
	extern "C"  __declspec(dllexport) int writeObjPropertyIPch(int count, char **mac, unsigned char **ip, int *port, int *net, char **router, unsigned char **routerip, int *routerport, int *obj, int *inst, int *prop, int *index, int *prty, char **bv, int *fault);
	extern "C"  __declspec(dllexport) int writeObjProperty(int count, char **mac, int *net, char **router, int *obj, int *inst, int *prop, int *index, int *prty, char **bv, int *fault);

	extern "C"  __declspec(dllexport) int GetDeviceListCount();
	//extern "C"  __declspec(dllexport) int getDevListInfo(int id, unsigned char *mac, unsigned char *ip, int *ipport, unsigned int *net, unsigned char *router, unsigned char *routerip, int *routerport);
	//extern "C"  __declspec(dllexport) int PrintDeviceListInfo(int id, char *mac, char *ip, char *ipport, char *net, char *router, char *routerip, char *routerport);
	extern "C"  __declspec(dllexport) int PrintDeviceListInfo(int id, char *mac, char *ip, char *ipport, char *net, char *router, char *routerip, char *routerport);
}

#ifdef USEAFDD

// AFDD dll functions March 2016
namespace AFDDdll{
	// MAG 171205 use LoadLibrary instead, load dynamically
	//extern "C" __declspec(dllimport) int AFDD(time_t dtime, double *input);
	//extern "C" __declspec(dllimport) int InitAFDD(void);
	//extern "C" __declspec(dllimport) int AFDDGetStates(int *vals);
	//extern "C" __declspec(dllimport) int StartTimer(void);
	//extern "C" __declspec(dllimport) int OpenAFDDWindow(void);

	
	//	extern "C" __declspec(dllimport) int AFDD(time_t dataTime, double *input);
//	extern "C" __declspec(dllimport) int InitAFDD(void);
//	//extern "C" __declspec(dllimport) int AFDDGetStates(int *vals);
//	extern "C" __declspec(dllimport) int StartTimer(void);
//	extern "C" __declspec(dllimport) int OpenAFDDWindow(void);
}
//typedef int(__stdcall *f_AFDD)(time_t t, float *input);
//typedef int(__stdcall *f_InitAFDD)();	// also works for StartTimer
//typedef int(__stdcall *f_AFDDGetStates)(int *v);
////typedef int(__stdcall *f)
#endif

//extern "C"  __declspec(dllexport) int writePVPropertyIPLV(char *mac, char *ip, char *ipport, char *net, char *router, char *routerip, char *routerport, char *obj, char *inst, char *bv, char *fault);
//extern "C"  __declspec(dllexport) int fnBACdllGetBAC(datatransfer *mydata);

// CBACnetTestModuleApp

/*BEGIN_MESSAGE_MAP(CBACnetTestModuleApp, CWinApp)
	ON_COMMAND(ID_HELP, &CWinApp::OnHelp)
END_MESSAGE_MAP()*/

// CBACnetTestModuleApp construction

CBACnetTestModuleApp::CBACnetTestModuleApp()
{
	// support Restart Manager
	m_dwRestartManagerSupportFlags = AFX_RESTART_MANAGER_SUPPORT_RESTART;

	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
	// for debugging

	//Alerts = new Alerts_t;
	BACnetList.clear();
	BACnetReadCount = 0;
	
	return;
}

CBACnetTestModuleApp::~CBACnetTestModuleApp()
{
	
}

TimedRequest::TimedRequest(){
	//CTime now(CTime::GetCurrentTime());
	
	bacdevice = -1;
	eventTime = CTime::GetCurrentTime();
	CTimeSpan ts = eventTime.GetSecond();
	eventTime -= ts;  // cut off seconds
	object = -1;
	instance = -1;
	readwrite = -1;
	value = -999.0;
	fpvar = -1;
	fprelate = 0;
	fpmodvar = -1;
	initOutOfService = -1;  // not yet scanned
	initValue = 0;
	initPriorityLevel = -1;	// not scanned or not used
	stale = 0;
	scaleAO = 0;
	scaleFactor = 1;
}

TimedRequest::TimedRequest(int dev, CTime	evTime, int obj, int inst, int rw, double val){
	bacdevice = dev;
	eventTime = evTime;
	object = obj;
	instance = inst;
	readwrite = rw;
	value = val;
	fpvar = -1;
	fprelate = 0;
	fpmodvar = -1;
	initOutOfService = -1;  // not yet scanned
	initValue = 0;
	initPriorityLevel = -1;	// not scanned or not used
	stale = 0;
	scaleAO = 0;
	scaleFactor = 1;
}

TimedRequest::TimedRequest(int dev, CTime	evTime, int obj, int inst, int rw, double val, FPvar *fpv){
	bacdevice = dev;
	eventTime = evTime;
	object = obj;
	instance = inst;
	readwrite = rw;
	value = val;
	fpvar = -1;
	fprelate = 0;
	fpmodvar = -1;
	initOutOfService = -1;  // not yet scanned
	initValue = 0;
	initPriorityLevel = -1;	// not scanned or not used
	stale = 0;
	scaleAO = 0;
	scaleFactor = 1;
}

TimedRequest::~TimedRequest()
{
	return;
}

// The one and only CBACnetTestModuleApp object

CBACnetTestModuleApp theApp;


#define DEVREADCOUNT 40
int 
CBACnetTestModuleApp::AddBACnetDevices()
{
	//getDevListInfo(
	//int id; 

	//unsigned char **umac;				// len 6 - raw chars, not printable
	//char **mac;				// len 14
	//unsigned char **ip;		// len 4
	//int *ipport;
	//int *net;
	//unsigned int *unet;
	//int *devid;
	//char **router;
	//unsigned char **urouter;
	//unsigned char **routerip;
	//int *routerport;

	char macch[20]; 
	char ipch[20]; 
	char ipportch[20]; 
	char netch[20]; 
	char routerch[20]; 
	char routeripch[20]; 
	char routerportch[20];
	int i;
	//int devCount;
	CString cs1;
	//int count;
	int status;

	//if (theApp.op != NULL){ fprintf(theApp.op, "Start AddBACnetDevices\n"); fflush(theApp.op);}

/*	umac = (unsigned char **)malloc(sizeof(unsigned char *)*DEVREADCOUNT);
	mac = (char **)malloc(sizeof(char *)*DEVREADCOUNT);
	router = (char **)malloc(sizeof(char *)*DEVREADCOUNT);
	urouter = (unsigned char **)malloc(sizeof(unsigned char *)*DEVREADCOUNT);
	ip = (unsigned char **)malloc(sizeof(unsigned char *)*DEVREADCOUNT);
	routerip =	(unsigned char **)malloc(sizeof(unsigned char *)*DEVREADCOUNT);
	ipport =	(int *)malloc(sizeof(int)*DEVREADCOUNT);
	routerport= (int *)malloc(sizeof(int)*DEVREADCOUNT);
	net = (int *)malloc(sizeof(int)*DEVREADCOUNT);
	unet = (unsigned int *)malloc(sizeof(unsigned int)*DEVREADCOUNT);
	devid = (int *)malloc(sizeof(int)*DEVREADCOUNT);*/
	
	//if (op != NULL) fprintf(op, "past malloc 1\n"); fflush(op);

	//i = sendWhoIs(mac, router, net, devid,DEVREADCOUNT,-1,-1);
	if (theApp.m_BACdlg != NULL) theApp.m_BACdlg->m_status.AddString(L"Sending who-is ETH");
	i = BACdll::sendWhoIsB();
	if ((i == -1) && (theApp.m_BACdlg != NULL)){
		theApp.m_BACdlg->m_status.AddString(L"There was an error sending the who-is over Ethernet.");
	}
	/*for (i = 0; i < DEVREADCOUNT; i++)
	{
		umac[i] = (unsigned char *)malloc(sizeof(unsigned char)* 14);
		mac[i] = (char *)malloc(sizeof(char)* 14);
		router[i] = (char *)malloc(sizeof(char)* 14);
		urouter[i] = (unsigned char *)malloc(sizeof(unsigned char)* 14);
		ip[i] = (unsigned char *)malloc(sizeof(unsigned char)* 4);
		routerip[i] = (unsigned char *)malloc(sizeof(unsigned char)* 4);
	}*/
	//if (op != NULL) fprintf(op, "past malloc 2\n"); fflush(op);
	if (theApp.m_BACdlg != NULL) theApp.m_BACdlg->m_status.AddString(L"Sending who-is UDP");
	BACdll::sendWhoIsUDP();
	Sleep(100);
	//if (op != NULL) fprintf(op, "past swiu\n"); fflush(op);


	//if (op != NULL) fprintf(op, "about to getDevListCount\n"); fflush(op);
	
	BACnetReadCount = BACdll::GetDeviceListCount();
	//if (theApp.op != NULL){ fprintf(theApp.op, "getDevListCount is %d\n", BACnetReadCount); fflush(theApp.op); }
	cs1.Format(L"Find %d devices", BACnetReadCount);
	if (theApp.m_BACdlg != NULL) theApp.m_BACdlg->m_status.AddString(cs1);

	//if (BACnetListCount > DEVREADCOUNT) i = DEVREADCOUNT;
	//BACnetList = new BACdev[BACnetListCount];
	BACnetList.resize(BACnetReadCount);
	//TRlist.resize(10);
	//if (theApp.op != NULL){ fprintf(theApp.op, "Starting for loop for %d iterations\n",i); fflush(theApp.op);}
	// initialize BACnetList and TRlist
	for (i = 0; i < BACnetReadCount; i++){
		//if (theApp.op != NULL){ fprintf(theApp.op, "   Loop iter %d/%d step 1\n",i,BACnetListCount); fflush(theApp.op);}
		//status = getDevListInfo(i, mac[0], ip[0], ipport, unet, urouter[0], routerip[0], routerport);
		status = BACdll::PrintDeviceListInfo(i, macch, ipch, ipportch, netch, routerch, routeripch, routerportch);
		if (status != 1) break;
		//cs1.Format(L"%dc: %x:%x:%x:%x:%x:%x", i, umac[0][0], umac[0][1], umac[0][2], umac[0][3], umac[0][4], umac[0][5] );

		//if (theApp.op != NULL){ fprintf(theApp.op, "   Loop iter %d/%d step 2- MAC %s IP %s Port %s Net %s RouterMAC %s RouterIP %s RouterPort %s\n", i, BACnetListCount, macch, ipch, ipportch, netch, routerch, routeripch, routerportch); fflush(theApp.op);}

		BACnetList[i].SetMAC(macch);
		BACnetList[i].SetIP(ipch);
		BACnetList[i].SetIPPort(ipportch);
		BACnetList[i].SetNet(netch);
		//if (urouter[0][0] + urouter[0][1] + urouter[0][2] > 0){
		if ((strlen(routerch) > 0) && (strncmp(routerch, "000000",6) != 0)){// has a valid router
			//if (theApp.op != NULL){ fprintf(theApp.op, "      Set Router MAC\n"); fflush(theApp.op);}
			BACnetList[i].SetRouterMAC(routerch);
			//if (theApp.op != NULL){ fprintf(theApp.op, "      Set Router IP\n"); fflush(theApp.op);}
			BACnetList[i].SetRouterIP(routeripch);
			//if (theApp.op != NULL){ fprintf(theApp.op, "      Set Router Port\n"); fflush(theApp.op);}
			BACnetList[i].SetRouterPort(routerportch);
			// set configID
			if (strcmp(routeripch,"0.0.0.0") == 0) {  // No IP on router, dev is MAC only too
				BACnetList[i].SetConfigID(2);
			} else {
				if (strlen(ipch) > 0) BACnetList[i].SetConfigID(0);  // dev and rtr have IP address
				else BACnetList[i].SetConfigID(1);					// dev has MAC, rtr has IP
			}
		} else {  // configID is 3 or 4
			if (strcmp(ipch,"0.0.0.0") != 0) BACnetList[i].SetConfigID(3);
			else BACnetList[i].SetConfigID(4);
		}
		// configID- 0:IP/rIP, 1: MAC/rIP, 2: MAC/rMAC, 3: IP only, 4: MAC only

		//TRlist[i].SetDevice(0);
		//if (theApp.op != NULL){ fprintf(theApp.op, "   Loop iter %d/%d step 3\n", i, BACnetListCount); fflush(theApp.op);}
	}

	return(1);
}


// called from the Net Scan button
int 
CBACnetTestModuleApp::UpdateBACnetDevices()
{
	//getDevListInfo(
	//int id; 

	/*unsigned char **umac;				// len 6 - raw chars, not printable
	char **mac;				// len 14
	unsigned char **ip;		// len 4
	int *ipport;
	int *net;
	unsigned int *unet;
	int *devid;
	char **router;
	unsigned char **urouter;
	unsigned char **routerip;
	int *routerport;*/

	char macch[20]; char ipch[20]; char ipportch[20]; char netch[20]; char routerch[20]; char routeripch[20]; char routerportch[20];
	
	int i;
	int nc;		// new count
	int oc;		// old count 
	CString cs1;
	//int count;
	int status;
	BACdev lbd;

	if (theApp.m_BACdlg != NULL) theApp.m_BACdlg->m_status.AddString(L"Sending who-is UDP");
	BACdll::sendWhoIsUDP();

	if (theApp.m_BACdlg != NULL) theApp.m_BACdlg->m_status.AddString(L"Sending who-is ETH");
	i = BACdll::sendWhoIsB();
	if ((i == -1) && (theApp.m_BACdlg != NULL)){
		theApp.m_BACdlg->m_status.AddString(L"There was an error sending the who-is over Ethernet.");
	}

	nc = BACdll::GetDeviceListCount();
	if(BACnetReadCount == nc) return 0;

	BACnetReadCount = nc;  // need to update so we don't loop through this every time

	cs1.Format(L"Find %d devices", BACnetReadCount);
	if (theApp.m_BACdlg != NULL) theApp.m_BACdlg->m_status.AddString(cs1);

	//m_BACdlg->m_status.AddString(L"Found new BACnet devices- adding to list");
	//if (theApp.op != NULL){ fprintf(theApp.op, "getDevListCount is %d\n", i); fflush(theApp.op); }

	//if (BACnetListCount > DEVREADCOUNT) i = DEVREADCOUNT;
	//BACnetList = new BACdev[BACnetListCount];
	//oc = BACnetList.size();
	
	//BACnetList.resize(nc); need to push at end of scan 
	
	//TRlist.resize(10);
	//if (theApp.op != NULL){ fprintf(theApp.op, "Starting for loop for %d iterations\n",i); fflush(theApp.op);}
	// initialize BACnetList and TRlist
	for (i = 0; i < nc; i++){  // was from oc to nc, but need to check for repeats between scanned lists and read lists
		//if (theApp.op != NULL){ fprintf(theApp.op, "   Loop iter %d/%d step 1\n",i,BACnetListCount); fflush(theApp.op);}
		//status = getDevListInfo(i, mac[0], ip[0], ipport, unet, urouter[0], routerip[0], routerport);
		status = BACdll::PrintDeviceListInfo(i, macch, ipch, ipportch, netch, routerch, routeripch, routerportch);
		if (status != 1) break;
		//cs1.Format(L"%dc: %x:%x:%x:%x:%x:%x", i, umac[0][0], umac[0][1], umac[0][2], umac[0][3], umac[0][4], umac[0][5] );

		//if (theApp.op != NULL){ fprintf(theApp.op, "   Loop iter %d/%d step 2- MAC %s IP %s Port %s Net %s RouterMAC %s RouterIP %s RouterPort %s\n", i, BACnetListCount, macch, ipch, ipportch, netch, routerch, routeripch, routerportch); fflush(theApp.op);}
		lbd.SetMAC(macch);
		lbd.SetIP(ipch);
		lbd.SetIPPort(ipportch);
		lbd.SetNet(netch);
		
		//BACnetList[i].SetMAC(macch);
		//BACnetList[i].SetIP(ipch);
		//BACnetList[i].SetIPPort(ipportch);
		//BACnetList[i].SetNet(netch);
		//if (urouter[0][0] + urouter[0][1] + urouter[0][2] > 0){
		if ((strlen(routerch) > 0) && (strncmp(routerch, "000000", 6) != 0)){// has a valid router
			lbd.SetRouterMAC(routerch);
			lbd.SetRouterIP(routeripch);
			lbd.SetRouterPort(routerportch);
			//BACnetList[i].SetRouterMAC(routerch);
			//BACnetList[i].SetRouterIP(routeripch);
			//BACnetList[i].SetRouterPort(routerportch);
			if (strcmp(routeripch, "0.0.0.0") == 0) {  // No IP on router, dev is MAC only too
				lbd.SetConfigID(2);
				//BACnetList[i].SetConfigID(2);
			} else {
				if (strlen(ipch) > 0) lbd.SetConfigID(0);  // dev and rtr have IP address
				else lbd.SetConfigID(1);					// dev has MAC, rtr has IP
				//if (strlen(ipch) > 0) BACnetList[i].SetConfigID(0);  // dev and rtr have IP address
				//else BACnetList[i].SetConfigID(1);					// dev has MAC, rtr has IP
			}
		} else {  // configID is 3 or 4
			//if (strcmp(ipch, "0.0.0.0") != 0) BACnetList[i].SetConfigID(3);
			//else BACnetList[i].SetConfigID(4);
			if (strcmp(ipch, "0.0.0.0") != 0) lbd.SetConfigID(3);
			else lbd.SetConfigID(4);
		}

		status = 0;  // assume not repeated
		for (oc = 0; oc < BACnetList.size(); oc++){
			if (BACnetList[oc].Compare(&lbd) == 1){  // they're the same!
				status = 1;
				break;
			}
		}

		if (status == 0){
			m_BACdlg->m_status.AddString(L"Found a new BACnet device on network- adding to list.");
			cs1.Format(L"There are already %d devices.", BACnetList.size());
			m_BACdlg->m_status.AddString(cs1);
			lbd.SetIndex(BACnetList.size());
			BACnetList.push_back(lbd);
		}
		// configID- 0:IP/rIP, 1: MAC/rIP, 2: MAC/rMAC, 3: IP only, 4: MAC only

		//TRlist[i].SetDevice(0);
		//if (theApp.op != NULL){ fprintf(theApp.op, "   Loop iter %d/%d step 3\n", i, BACnetListCount); fflush(theApp.op);}
	}

	return(1);
}

// CBACnetTestModuleApp initialization

BOOL 
CBACnetTestModuleApp::InitInstance()
{
	// InitCommonControlsEx() is required on Windows XP if an application
	// manifest specifies use of ComCtl32.dll version 6 or later to enable
	// visual styles.  Otherwise, any window creation will fail.
	INITCOMMONCONTROLSEX InitCtrls;
	InitCtrls.dwSize = sizeof(InitCtrls);
	// Set this to include all the common control classes you want to use
	// in your application.
	InitCtrls.dwICC = ICC_WIN95_CLASSES;
	InitCommonControlsEx(&InitCtrls);

	CWinApp::InitInstance();

	AfxEnableControlContainer();

	// Create the shell manager, in case the dialog contains
	// any shell tree view or shell list view controls.
	CShellManager *pShellManager = new CShellManager;

	// Activate "Windows Native" visual manager for enabling themes in MFC controls
	CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerWindows));

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	// of your final executable, you should remove from the following
	// the specific initialization routines you do not need
	// Change the registry key under which our settings are stored
	// TODO: You should modify this string to be something appropriate
	// such as the name of your company or organization
	SetRegistryKey(_T("Local AppWizard-Generated Applications"));

	setlocale(LC_ALL, "");
	//op = fopen("BTM Status.txt", "a");

	// BACnet initialization- get device list
	//sendWhoIsB();
	//sendWhoIsUDP();
	//Sleep(500);
	//HINSTANCE hGetProcIDDLL = LoadLibrary(L"EAFDD-VAV.dll");

	//AFDD = (f_AFDD)GetProcAddress(hGetProcIDDLL, "AFDD");
	//InitAFDD = (f_InitAFDD)GetProcAddress(hGetProcIDDLL, "InitAFDD");
	//AFDDGetStates= (f_AFDDGetStates) GetProcAddress(hGetProcIDDLL, "AFDDGetStates");
	//StartTimer = (f_InitAFDD) GetProcAddress(hGetProcIDDLL, "StartTimer");

	// MAG 160711 comment out initial scan
	//try{
	//	AddBACnetDevices();
	//}
	//catch (...){
	//	//fprintf(theApp.op, "ERROR- Catch statement after AddBACnetDevices call\n");
	//	//fflush(theApp.op);
	//}

	LaunchState = 0;  
	writePriorityLevel = WRITE_LEVEL;
	CBACnetTestModuleDlg dlg;
	m_pMainWnd = &dlg;
	m_BACdlg = &dlg;	// MAG added

	// NOTE- if changing out-of-service defaults, be sure to also modify the default checkboxes in the GUI (MENU1)
	for (int i = 0; i < 20; i++) sendOutOfService[i] = 0;
	sendOutOfService[AI] = 1;
	sendOutOfService[BI] = 1;
	sendOutOfService[MSI] = 1;

#ifdef USEAFDD
	
	hLinkDLL = LoadLibrary(L"EAFDD-VAV.dll");	// adds ".dll" bydefault
	if (hLinkDLL == NULL){
		char mypath[MAX_PATH];
		dlg.m_status.AddString(L"ERROR- Could not load EAFDD-VAV.DLL, please put this file in the application directory and restart.");
		_getcwd(mypath, MAX_PATH);

		LPVOID lpMsgBuf;
		LPVOID lpDisplayBuf;
		DWORD dw = GetLastError();

		FormatMessage(
			FORMAT_MESSAGE_ALLOCATE_BUFFER |
			FORMAT_MESSAGE_FROM_SYSTEM |
			FORMAT_MESSAGE_IGNORE_INSERTS,
			NULL,
			dw,
			MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
			(LPTSTR)&lpMsgBuf,
			0, NULL);

		// Display the error message and exit the process
		LPTSTR lpszFunction = L"TEST";
		lpDisplayBuf = (LPVOID)LocalAlloc(LMEM_ZEROINIT,
			(lstrlen((LPCTSTR)lpMsgBuf) + lstrlen((LPCTSTR)lpszFunction) + 40) * sizeof(TCHAR));
		StringCchPrintf((LPTSTR)lpDisplayBuf,
			LocalSize(lpDisplayBuf) / sizeof(TCHAR),
			TEXT("%s failed with error %d: %s"),
			lpszFunction, dw, lpMsgBuf);
		MessageBox(NULL, (LPCTSTR)lpDisplayBuf, TEXT("Error"), MB_OK);

		LocalFree(lpMsgBuf);
		LocalFree(lpDisplayBuf);

	} else {
		try{
				//extern "C" __declspec(dllexport) int AFDD(time_t dataTime, float *input);
				//extern "C" __declspec(dllexport) int InitAFDD(void);
				//extern "C" __declspec(dllexport) int AFDDGetStates(int *vals);
				//extern "C" __declspec(dllexport) int StartTimer(void);
				//extern "C" __declspec(dllimport) int OpenAFDDWindow(void);

				AFDD = (f_IntTimeDouble)GetProcAddress(hLinkDLL, "AFDD");
				InitAFDD = (f_IntVoid)GetProcAddress(hLinkDLL, "InitAFDD");
				AFDDGetStates = (f_IntInt)GetProcAddress(hLinkDLL, "AFDDGetStates");
				StartTimer = (f_IntVoid)GetProcAddress(hLinkDLL, "StartTimer");
				OpenAFDDWindow = (f_IntVoid)GetProcAddress(hLinkDLL, "OpenAFDDWindow");

				if ((AFDD == NULL) || (InitAFDD == NULL) || (AFDDGetStates == NULL) || (StartTimer == NULL) || (OpenAFDDWindow == NULL)){
					dlg.m_status.AddString(L"Error linking to subroutine in DLL.  Please check that correct version is available.");
					return FALSE;
				}

				InitAFDD();
				StartTimer();
				//std::async(InitAFDD);

				// MAG 171205 change to load dynamically (above)
				//AFDDdll::InitAFDD();
				//AFDDdll::StartTimer();

				//AFDDdll::OpenAFDDWindow();
		}
		catch (...){
		}
	}
#endif

	INT_PTR nResponse = dlg.DoModal();
	if (nResponse == IDOK){
		// TODO: Place code here to handle when the dialog is
		// dismissed with OK
	} else if (nResponse == IDCANCEL){
		// TODO: Place code here to handle when the dialog is
		//  dismissed with Cancel
	} else if (nResponse == -1){
		TRACE(traceAppMsg, 0, "Warning: dialog creation failed, so application is terminating unexpectedly.\n");
		TRACE(traceAppMsg, 0, "Warning: if you are using MFC controls on the dialog, you cannot #define _AFX_NO_MFC_CONTROLS_IN_DIALOGS.\n");
	}

	// Delete the shell manager created above.
	if (pShellManager != NULL){
		delete pShellManager;
	}

	//fclose(op);

	//	int m_nCallbackTimer = ::SetTimer(NULL,2, 3750, &(CBACnetTestModuleApp::MyTimerProc));
	//	SetTimer(NULL,2,2000,)

	// Since the dialog has been closed, return FALSE so that we exit the
	//  application, rather than start the application's message pump.
	return FALSE;
}	// end InitInstance


/*
void CALLBACK CBACnetTestModuleApp::MyTimerProc(
	HWND hWnd,      // handle of CWnd that called SetTimer
	UINT nMsg,      // WM_TIMER
	UINT_PTR nIDEvent,   // timer identification
	DWORD dwTime    // system time
	)
{
	MessageBeep(0x00000030L);   // Windows question sound.
	}*/
void
TimedRequest::ResetLine()
{
	SetScaleAO();
	ResetStale();
	value = -999.0;
	initOutOfService = -1;
	initPriorityLevel = -1;
}

CTime 
TimedRequest::GetEventTime()
{
	return(eventTime);
}


int 
TimedRequest::SetEventTime(CTime newtime)
{
	if (newtime == -1) return 0;
	eventTime = newtime;
	return 1;
}

int 
TimedRequest::SetEventTime(struct tm *newtime)
{
	if (newtime == NULL){	// set to now
		CTime eventTime2 = CTime::GetCurrentTime();
		CTimeSpan nextmin = CTimeSpan(0, 0, 0, 60 - eventTime2.GetSecond());
		eventTime = eventTime2 + nextmin;
		return 1;
	}
	int y = newtime->tm_year;
	if (y < 1900) y += 1900;
	CTime nt(y,newtime->tm_mon+1,newtime->tm_mday,newtime->tm_hour,newtime->tm_min,newtime->tm_sec,newtime->tm_isdst);
	eventTime = nt;
	return 1;
}


// Sets the value of bacdevice
int 
TimedRequest::SetDevice(int id)
{
	if (id < 0){
		return 0;
	}
	bacdevice = id;
	return 1;
}


// Returns the value of bacdevice
int 
TimedRequest::GetDevice()
{
	return bacdevice;
}

// sets the value of object
// NOTE nobj is the index of the drop-down, not the object identifier
int 
TimedRequest::SetBACnetObject(int nobj)
{
	object = nobj;

	return 1;
}


// sets the value of object
// NOTE nobj is the index of the drop-down, not the object identifier
int 
TimedRequest::SetBACnetObjectIndex(int nobj)
{
	switch (nobj){
		case 0:
		case 1:
		case 2:
		case 3:
		case 4:
		case 5: object = nobj; break;
		case 6: object = 13; break;	// multi-state input
		case 7: object = 14; break;	// multi-state output
		case 8: object = 19; break;	// multi-state value
		default:
			return(0);  // only allowing AI to BV, and MI to MV
	}
	//object = nobj;
	//cs1.Format(L"Change object to %d", object);
	//theApp.m_BACdlg->m_status.AddString(cs1);

	return 1;
}


// returns the value of the object
int 
TimedRequest::GetBACnetObject()
{
	return object;
}


// sets the value of the object instance
int 
TimedRequest::SetInstance(int ninst)
{
	if ((ninst < 0)){// || (ninst >= 4194303)){	// MAG 160325 fix line, max was set to 0xFFFF
		return 0;
	}
	if (ninst >= 4194303) ninst &= 0x3FFFFF;// MAG 170420 sometimes it's been combined with object encoding, this strips off the type and leaves instance
	instance = ninst;
	//cs1.Format(L"Change BACnet Object instance to %d", instance);
	//theApp.m_BACdlg->m_status.AddString(cs1);
	return 1;
}


// returns the value of the oject instance
int 
TimedRequest::GetInstance()
{
	return (instance);
}


int
TimedRequest::SetScaleFactor(double nval)
{
	scaleFactor = nval;
	scaleAO = 1;	  // just set value instead of call SetScale

	return 1;
}

double
TimedRequest::GetScaleFactor()
{
	return scaleFactor;
}


// sets the value of the read/write property
int 
TimedRequest::SetRW(int nrw)
{
	if ((nrw < 0) || (nrw > 2)) return(0);
	readwrite = nrw;
	//cs1.Format(L"Change RW to %s", (readwrite)?L"write":L"read");
	//theApp.m_BACdlg->m_status.AddString(cs1);
	return (1);
}


// returns the value of the read/write property
int 
TimedRequest::GetRW()
{
	return (readwrite);
}

// sets the value of the value variable (really?)
int 
TimedRequest::SetValue(double nval)
{
	value = nval;
	stale = 0;
	if ((object == AO)&&(value > 1.1))
	{
		scaleAO = 1;	  // just set value instead of call SetScale
	}

	// MAG 180702 if a read event, and it has a variable, update variable value
	if ((readwrite == 0)&&(fpvar > 0)){
		theApp.VARlist[fpvar].SetValue(nval);
	}
	//cs1.Format(L"Change Value to %f", value);
	//theApp.m_BACdlg->m_status.AddString(cs1);
	return 1;
}


// if you have to ask...
// NOTEW- if there is a variable or operator used, it will be evaluated in ProcessVar
double 
TimedRequest::GetValue()
{
	double dval;

	if (fpvar < 0) return (value);  // variable not used, most common case
	return ProcessVar();
}

int 
TimedRequest::GetInitOOS() {
	return initOutOfService;
}

void 
TimedRequest::SetInitOOS(int i) {
	if (i < -1) return;
	if (i > 1) return;
	initOutOfService = i;

	return;
}


double 
TimedRequest::ProcessVar()
{
	double curval;

	if (fpvar < 0) return 0;
	if (fpvar >= theApp.VARlist.size()) return 0;
	if (readwrite == 0) return value;// read values not affected by fpvalue, operator
	if (readwrite == 2) return value;// reset values should not have variables etc.

	if (fpmodvar == -1) {
		curval = fpvalue; // use value, not variable
	} else {
		curval = theApp.VARlist[fpmodvar].GetValue();
	}
	switch (fprelate){
		case 1: return(theApp.VARlist[fpvar].GetValue() + curval);
		case 2: return(theApp.VARlist[fpvar].GetValue() - curval);
		case 3: return(theApp.VARlist[fpvar].GetValue() * curval );
		case 4:	if (curval == 0) return 0;
				return(theApp.VARlist[fpvar].GetValue()/ curval);
		case 5: return(curval - theApp.VARlist[fpvar].GetValue());  // MAG order switched from case 2
		case 6:	if (theApp.VARlist[fpvar].GetValue() == 0) return 0;
				return(curval / theApp.VARlist[fpvar].GetValue());
		case 7:
			if (readwrite == 0){	// reading
				theApp.VARlist[fpvar].SetValue(value);
				return 1;
			}
			break;
		default: return theApp.VARlist[fpvar].GetValue();	// MAG 180709 NOTE- can get rid of this and let fall through if it remains the same
			break;
	}

	return theApp.VARlist[fpvar].GetValue();
}


void 
TimedRequest::SetInitValues(int i, double val)
{
	initPriorityLevel = i;
	initValue = val;
}


void 
TimedRequest::GetInitValues(int *i, double *val)
{
	if (val == NULL) return;
	if (i == NULL) return;

	try {
		memcpy(i, &initPriorityLevel, sizeof(int));
		memcpy(val, &initValue, sizeof(double));
	}
	catch (...) {
		return;
	}

	return;
}

void
TimedRequest::IncStale() {
	stale++;
}

int
TimedRequest::GetStale() {
	return stale;
}

// MAG Note- stale set to 0 in SetValue
void
TimedRequest::ResetStale() {
	stale = 0;
}

int
TimedRequest::GetScaleAO()
{
	return scaleAO;
}

void
TimedRequest::SetScaleAO(int i)
{
	if (i == 0) scaleAO = 0;
	else scaleAO = 1;
}

#define READREQCOUNT 5

void 
CBACnetTestModuleApp::InitIPH(void)
{
	// MAG 160711 set up iph
	iph.mac = (char **)malloc(sizeof(char *)*IPHMAX);
	iph.bv = (char **)malloc(sizeof(char *)*IPHMAX);
	iph.router = (char **)malloc(sizeof(char *)*IPHMAX);
	//bv2 = (char **)malloc(sizeof(char *));
	iph.ip = (unsigned char**)malloc(sizeof(unsigned char *)*IPHMAX);
	iph.routerip = (unsigned char**)malloc(sizeof(unsigned char *)*IPHMAX);
	iph.index = (int *)malloc(sizeof(int)*IPHMAX);
	iph.inst = (int *)malloc(sizeof(int)*IPHMAX);
	iph.ipport = (int *)malloc(sizeof(int)*IPHMAX);
	iph.routerport = (int *)malloc(sizeof(int)*IPHMAX);
	iph.net = (int *)malloc(sizeof(int)*IPHMAX);
	iph.obj = (int *)malloc(sizeof(int)*IPHMAX);
	iph.prop = (int *)malloc(sizeof(int)*IPHMAX);
	iph.prty = (int *)malloc(sizeof(int)*IPHMAX);
	for (int i = 0; i<IPHMAX; i++){
		iph.mac[i] = (char *)malloc(20);
		iph.router[i] = (char *)malloc(20);
		iph.bv[i] = (char *)malloc(20);
		//bv2[i] = (char *)malloc(20);
		iph.ip[i] = (unsigned char *)malloc(4);
		iph.routerip[i] = (unsigned char *)malloc(4);
	}
	fault = (int *)malloc(sizeof(int)*IPHMAX);
}


int 
CBACnetTestModuleApp::RunRequest(int rid)
{
	BACdev *mybd;
	int i;
	int idev;
	int rwReturn=0;	// holds the return value of read/write requests, to be used in results printout
	double nval;
	int resetVal = -1;
	CString status;
	CString cs1;
	CString csp(" ");

	//int count;
	
	/*char **mac;
	char **ip;
	int *ipport;
	int *net;
	char **router;
	char **routerip;
	int *routerport;
	int *obj;
	int *inst;
	int *prty;	// priority for writ
	char **bv;
	int *property;  // used for write property- to set out-of-service
	int *index;		// used for write property- to set out-of-service
	*/
	//unsigned char **ipb;
	//int *fault;
	//unsigned char **routeripb;

	if (rid >= TRlist.size()) return 0;
	if (rid < 0) return 0;
	idev = TRlist[rid].GetDevice();
	if (idev < 0) return 0;	// device not set
	if (idev >= BACnetList.size()) return 0;

	//memset(&iph, 0, sizeof(IPhelper));

	//routeripb = (unsigned char **)malloc(sizeof(unsigned char *)*IPHMAX);
	//fault = (int *)malloc(sizeof(int)*IPHMAX);
	//ipb = (unsigned char **)malloc(sizeof(unsigned char *)*IPHMAX);
	/*mac = (char **)malloc(sizeof(char *)*READREQCOUNT);
	router = (char **)malloc(sizeof(char *)*READREQCOUNT);
	ip = ( char **)malloc(sizeof( char *)*READREQCOUNT);
	routerip = (char **)malloc(sizeof(char *)*READREQCOUNT);
	ipport = (int *)malloc(sizeof(int)*READREQCOUNT);
	routerport= (int *)malloc(sizeof(int)*READREQCOUNT);
	net = (int *)malloc(sizeof(int)*READREQCOUNT);
	obj = (int *)malloc(sizeof(int)*READREQCOUNT);
	inst = (int *)malloc(sizeof(int)*READREQCOUNT);
	prty = (int *)malloc(sizeof(int)*READREQCOUNT);
	bv = (char **)malloc(sizeof(char *)*READREQCOUNT);

	*/
	//for (i = 0; i < IPHMAX; i++){
		//mac[i] = (char *)malloc(sizeof(char)* 20);
		//router[i] = (char *)malloc(sizeof(char)* 20);
		//ip[i] = ( char *)malloc(sizeof( char)* 20);
		//ipb[i] = (unsigned char *)malloc(sizeof(unsigned char)* 20);
		//routerip[i] = (char *)malloc(sizeof(char)* 20);
		//routeripb[i] = (unsigned char *)malloc(sizeof(unsigned char)* 20);
		//bv[i] = (char *)malloc(sizeof(char)* 20);
	//}


	// find BACnet device with index idev
	for (i = 0; i < BACnetList.size(); i++){
		if (BACnetList[i].GetIndex() == idev){
			idev = i;
			break;
		}
	}	// if not found, just use original idev


	mybd = &BACnetList[idev];
	mybd->GetMAC(iph.mac[0]);
	mybd->GetRouterMAC(iph.router[0]);
	iph.net[0] = mybd->GetNet();
	iph.obj[0] = TRlist[rid].GetBACnetObject();
	iph.inst[0] = TRlist[rid].GetInstance();
	mybd->GetIP(iph.ip[0]);
	mybd->GetRouterIP(iph.routerip[0]);
	iph.ipport[0] = mybd->GetIPPort();
	iph.routerport[0] = mybd->GetRouterPort();
	if (iph.routerport[0] == 0)
	{
		iph.routerport[0] = 0xBAC0;
	}

	i = 0;
	
	switch (TRlist[rid].GetRW()) {
		case 0:   // READING VALUE
			// string is for debugging only
			status.Format(L"Reading value from device %d MAC ", TRlist[rid].GetDevice());
			status += iph.mac[0];
			status += " net = ";
			cs1.Format(L"%d", iph.net[0]);
			status += cs1;
			status += " router = ";
			status += iph.router[0];

			status += " obj = ";
			cs1.Format(L"%d", iph.obj[0]);
			status += cs1;
			status += " inst = ";
			cs1.Format(L"%d", iph.inst[0]);
			status += cs1;
			if ((mybd->GetConfigID() == 4) || (mybd->GetConfigID() == 2)) {
				theApp.m_BACdlg->m_status.AddString(status);
				rwReturn = BACdll::readPVProperty(1, iph.mac, iph.net, iph.router, iph.obj, iph.inst, iph.bv, fault);
			}
			else {
				status += " IP = ";
				status += iph.ip[0][0];
				status == ".";
				status += iph.ip[0][1];
				status == ".";
				status += iph.ip[0][2];
				status == ".";
				status += iph.ip[0][3];
				rwReturn = BACdll::readPVPropertyIP(1, iph.mac, iph.ip, iph.ipport, iph.net, iph.router, iph.routerip, iph.routerport, iph.obj, iph.inst, iph.bv, fault);
			}

			if (strcmp(iph.bv[0], "ERR: Timeout on request") == 0) {

				Sleep(50);	// take a short break and send it again.
				if ((mybd->GetConfigID() == 4) || (mybd->GetConfigID() == 2)) {
					//theApp.m_BACdlg->m_status.AddString(status);
					rwReturn = BACdll::readPVProperty(1, iph.mac, iph.net, iph.router, iph.obj, iph.inst, iph.bv, fault);
				}
				else {
					rwReturn = BACdll::readPVPropertyIP(1, iph.mac, iph.ip, iph.ipport, iph.net, iph.router, iph.routerip, iph.routerport, iph.obj, iph.inst, iph.bv, fault);
				}


				if (strcmp(iph.bv[0], "ERR: Timeout on request") == 0) {	// still screwed up =[
					TRlist[rid].IncStale();
					status.Format(L"EVENT %d: Timeout on request (s=%d).", rid, TRlist[rid].GetStale());
					m_BACdlg->m_status.AddString(status);
					//i = 0;
					return 0;
				}
				// MAG 180628 changed path, now this always executes- error now returns above
			}
			nval = atof(iph.bv[0]);
			TRlist[rid].SetValue(nval);
			//if (TRlist[rid].GetRW() == 0) { // save values to variable for read requests
				i = TRlist[rid].GetFPV();
				if ((i >= 0) && (VARlist.size() > i)) VARlist[i].SetValue(nval);
			//}
			//m_BACdlg->mybtm[rid].SetValue(nval);
			m_BACdlg->UpdateEvents();
			status.Format(L"EVENT %d: Read Value: ", rid);
			status += iph.bv[0];
			m_BACdlg->m_status.AddString(status);

			break;
		case 1: // WRITING VALUE 
			// MAG 170327 add out of service check, called immediately before writes
			// NOTE- may have to have this run sooner if timing is an issue, could have request run 5s earlier
			// check out of service
			if (TRlist[rid].GetInitOOS() == -1) {
				iph.prop[0] = 81;  // out of service  
				iph.index[0] = -1;	// no index
				if ((mybd->GetConfigID() == 4) || (mybd->GetConfigID() == 2)) {
					rwReturn = BACdll::readObjProperty(1, iph.mac, iph.net, iph.router, iph.obj, iph.inst, iph.prop, iph.index, iph.bv, fault);
				}
				else {
					rwReturn = BACdll::readObjPropertyUDPIP(1, iph.mac, iph.ip, iph.ipport, iph.net, iph.router, iph.routerip, iph.routerport, iph.obj, iph.inst, iph.prop, iph.index, iph.bv, fault);
				}
				// convert text return value to int, set to TRlist
				if (strstr(iph.bv[0], "Timeout") == NULL) {
					i = atoi(iph.bv[0]);
					TRlist[rid].SetInitOOS(i);	// set to 0 or 1
					status.Format(L"Initial Out Of Service check- line %d, value is %d", rid, i);
				}
				else {
					TRlist[rid].SetInitOOS(0);
					status.Format(L"Initial Out Of Service check- Timeout on response.");
				}
				theApp.m_BACdlg->m_status.AddString(status);

				// check for value at current priority level by reading priority-array (87)
				iph.prop[0] = 87;  // out of service  
				iph.index[0] = writePriorityLevel;	// index is the priority level
				if ((mybd->GetConfigID() == 4) || (mybd->GetConfigID() == 2)) {
					rwReturn = BACdll::readObjProperty(1, iph.mac, iph.net, iph.router, iph.obj, iph.inst, iph.prop, iph.index, iph.bv, fault);
				}
				else {
					rwReturn = BACdll::readObjPropertyUDPIP(1, iph.mac, iph.ip, iph.ipport, iph.net, iph.router, iph.routerip, iph.routerport, iph.obj, iph.inst, iph.prop, iph.index, iph.bv, fault);
				}
				// check text return value, save if found
				if (strstr(iph.bv[0], "NULL") != NULL) {	// NULL would mean it's not used, anything else would be a value
					TRlist[rid].SetInitValues(writePriorityLevel, atof(iph.bv[0]));
					status.Format(L"Initial Value- Priority Level %d, value %s", writePriorityLevel, iph.bv[0]);
				}
				else {
					status.Format(L"Priority Level value check- no value found.");
				}
				theApp.m_BACdlg->m_status.AddString(status);

				//property = (int *)malloc(sizeof(int)*READREQCOUNT);
				//index = (int *)malloc(sizeof(int)*READREQCOUNT);
				iph.prop[0] = 81;  // out of service  
				iph.index[0] = -1;	// no index

				iph.prty[0] = writePriorityLevel;	// NOTE- priority in RunReset must match this value

				nval = TRlist[rid].GetValue();
				//sprintf_s(iph.bv[0], 20, "%f", nval);  
				//strcpy(iph.bv[0], "1");// set out of service to 1
				iph.bv[0][0] = '1';
				iph.bv[0][1] = 0;

				status.Format(L"Writing value to device %d MAC ", TRlist[rid].GetDevice());
				status += iph.mac[0];
				status += " net = ";
				cs1.Format(L"%d", iph.net[0]);
				status += cs1;
				status += " router = ";
				status += iph.router[0];

				status += " obj = ";
				cs1.Format(L"%d", iph.obj[0]);
				status += cs1;
				status += " isnt = ";
				cs1.Format(L"%d", iph.inst[0]);
				status += cs1;
				status += " val = ";
				cs1.Format(L"%f", nval);

				if ((mybd->GetConfigID() == 4) || (mybd->GetConfigID() == 2)) {
					theApp.m_BACdlg->m_status.AddString(cs1);
					//i = writePVProperty(1, mac, net, router, obj, inst, prty, bv, fault);
					if (sendOutOfService[iph.obj[0]] == 1) { // MAG NOTE outofservice is reset in RunReset
						rwReturn = BACdll::writeObjProperty(1, iph.mac, iph.net, iph.router, iph.obj, iph.inst, iph.prop, iph.index, iph.prty, iph.bv, fault);
					}

					nval = TRlist[rid].GetValue();
					sprintf_s(iph.bv[0], 20, "%f", nval);
					iph.prop[0] = 85; // present value

					rwReturn = BACdll::writePVProperty(1, iph.mac, iph.net, iph.router, iph.obj, iph.inst, iph.prty, iph.bv, fault);
				}
				else {
					status += " IP = ";
					status += iph.ip[0][0];
					status == ".";
					status += iph.ip[0][1];
					status == ".";
					status += iph.ip[0][2];
					status == ".";
					status += iph.ip[0][3];

					if (sendOutOfService[iph.obj[0]] == 1) {// MAG NOTE outofservice is reset in RunReset
						rwReturn = BACdll::writeObjPropertyIPch(1, iph.mac, iph.ip, iph.ipport, iph.net, iph.router, iph.routerip, iph.routerport, iph.obj, iph.inst, iph.prop, iph.index, iph.prty, iph.bv, fault);
					}

					nval = TRlist[rid].GetValue();
					sprintf_s(iph.bv[0], 20, "%f", nval);
					iph.prop[0] = 85; // present value

					rwReturn = BACdll::writePVPropertyIP(1, iph.mac, iph.ip, iph.ipport, iph.net, iph.router, iph.routerip, iph.routerport, iph.obj, iph.inst, iph.prty, iph.bv, fault);
				}
			}  // end else WRITING VALUE
			nval = atof(iph.bv[0]);
			TRlist[rid].SetValue(nval);
			status.Format(L"EVENT %d: Write Value: ", rid);
			status += iph.bv[0];
			m_BACdlg->m_status.AddString(status);

			break;
		case 2:
			resetVal = RunReset(rid);
			if (resetVal == 1) {
				cs1.Format(L"EVENT %d: Reset has been sent.", rid);
			} else {
				cs1.Format(L"EVENT %d: ERR on reset.", rid);
			}
			m_BACdlg->m_status.AddString(cs1);
			break;
		default: // uh oh...
			break;
	}

	//else {
	
/*	nval = atof(iph.bv[0]);
		TRlist[rid].SetValue(nval);
		if (TRlist[rid].GetRW() == 0){ // save values to variable for read requests
			i = TRlist[rid].GetFPV();
			if ((i >= 0)&&(VARlist.size() > i)) VARlist[i].SetValue(nval);
		}
		//m_BACdlg->mybtm[rid].SetValue(nval);
		m_BACdlg->UpdateEvents();
	//}

	if (TRlist[rid].GetRW() == 0)	{
		status.Format(L"EVENT %d: Read Value: ", rid);
		status += iph.bv[0];
		m_BACdlg->m_status.AddString(status);
	} else {
		status.Format(L"EVENT %d: Write Value: ", rid);
		status += iph.bv[0];
		m_BACdlg->m_status.AddString(status);
	}
	*/

	if (evOut != NULL){
		cs1 = TRlist[rid].GetEventTime().Format("%c");
		fprintf(evOut, "EVENT REPORT: Event ID %d | Time %ls | Send OutOfService %d | Write Priority Level %d\n", rid, cs1.GetBuffer(),sendOutOfService[TRlist[rid].GetBACnetObject()],writePriorityLevel);
		switch (TRlist[rid].GetRW()){
		case 0:
			fprintf(evOut, "Read value: %s\n", iph.bv[0]);
			fprintf(evOut, "Read status: %d\n", rwReturn);
			break;
		case 1:
			fprintf(evOut, "Write value: %s\n", iph.bv[0]);
			fprintf(evOut, "Write status: %d\n", rwReturn);
			break;
		case 2:
			fprintf(evOut, "Reset event return value: %d", resetVal);
			break;
		}
		fprintf(evOut,"END REPORT\n* * * * * * *\n");
		fflush(evOut);

		/*cs1.Format(L"EVENT REPORT: Event ID %d  Time ", rid);
		cs1 += TRlist[rid].GetEventTime().Format("%c");
		evOut.Write(cs1,cs1.GetLength());
		if (TRlist[rid].GetRW() == 0){
			cs1.Format(L"\nRead value: %s\n", bv[0]);
			evOut.Write(cs1, cs1.GetLength());
			cs1.Format(L"\nRead status: %d\n", i);
			evOut.Write(cs1, cs1.GetLength());
		} else {
			cs1.Format(L"\Write value: %s\n", bv[0]);
			evOut.Write(cs1, cs1.GetLength());
			cs1.Format(L"\Write status: %d\n", i);
			evOut.Write(cs1, cs1.GetLength());
		}
		evOut.Write("END REPORT\n* * * * * * *\n",47);*/
	}
	//status.Format(L"Return value is %d", i);
	//m_BACdlg->m_status.AddString(status);

	// return value of 1 means success
	/*if (i == 1){
		nval = atof(bv[0]);
		TRlist[rid].SetValue(nval);
		//m_BACdlg->mybtm[rid].SetValue(nval);
		m_BACdlg->UpdateEvents();
	}*/

#ifdef USEAFDD
	if (rid == TRlist.size() - 1){
		SendDataAFDD();	// MAG send data before resetting time
		if(TRlistRepeat > 0)
			ResetDelay(TRlistRepeat);
	}
#endif

	return 1;
}


int
CBACnetTestModuleApp::ResetDelay(int interval)
{
	// TODO: Add your control notification handler code here
	CTime		tnow = CTime::GetCurrentTime();
	CTime		tnext;
	CTime		tstart;	// original start time
	CTimeSpan	ts(0, 0, 1, 0);  // set to 1 minute
	unsigned int	i;
	//struct tm	testtm;
	//time_t		test_t;

	tnow += ts;
	ts = tnow.GetSecond();
	tnow -= ts;
	//test_t = tnow.GetTime();
	//localtime_s(&testtm, &test_t);
	
	ts = CTimeSpan(0, 0, interval-1, 0);// NOTE- 1 minute is added to interval by code above, requiring the '-1' here
	tnext = tnow + ts;
	//test_t = tnext.GetTime();
	//localtime_s(&testtm, &test_t);

	if (TRlist.size() == 1){
		TRlist[0].SetEventTime(tnext);
		m_BACdlg->UpdateEvents();
		//mybtm[0].SetActivationTime(tnow);
		return 1;
	}
	
	tstart = TRlist[0].GetEventTime();
	TRlist[0].SetEventTime(tnext);
	m_BACdlg->mybtm[0].SetActivationTime(tnext);
	for (i = 1; i < TRlist.size(); i++){
		ts = TRlist[i].GetEventTime() - tstart;
		TRlist[i].SetEventTime(tnext + ts);
		//m_BACdlg->mybtm[i].SetActivationTime(tnext+ts);  // MAG 160318 comment out, should be taken care of by updateevents
	}
	m_BACdlg->UpdateEvents();

	return 1;
}

// MAG 160705 todo: clean up the heinous memory leaks in this subroutine
// MAG resets value of indicated BACnet object on controller if it's been overwritten.
int 
CBACnetTestModuleApp::RunReset(int rid)
{
	BACdev *mybd;
	int i;
	int idev;
	//double nval;
	CString status;
	CString cs1;
	CString csp(" ");

	//int count;
	//unsigned char **routeripb;
	//unsigned char **ipb;
	//int *fault;
	/*
	char **mac;
	char **ip;
	int *ipport;
	int *net;
	char **router;
	char **routerip;
	int *routerport;
	int *obj;
	int *inst;
	int *prty;	// priority for write
	char **bv;
	*/

	if (rid >= TRlist.size()) return 0;
	if (rid < 0) return 0;
	idev = TRlist[rid].GetDevice();
	if (idev < 0) return 0;	// device not set
	if (idev >= BACnetList.size()) return 0;

	/*
	mac = (char **)malloc(sizeof(char *)*READREQCOUNT);
	router = (char **)malloc(sizeof(char *)*READREQCOUNT);
	ip = (char **)malloc(sizeof(char *)*READREQCOUNT);
	routerip = (char **)malloc(sizeof(char *)*READREQCOUNT);
	ipport = (int *)malloc(sizeof(int)*READREQCOUNT);
	routerport = (int *)malloc(sizeof(int)*READREQCOUNT);
	net = (int *)malloc(sizeof(int)*READREQCOUNT);
	obj = (int *)malloc(sizeof(int)*READREQCOUNT);
	inst = (int *)malloc(sizeof(int)*READREQCOUNT);
	prty = (int *)malloc(sizeof(int)*READREQCOUNT);
	bv = (char **)malloc(sizeof(char *)*READREQCOUNT);
	*/
	//routeripb = (unsigned char **)malloc(sizeof(unsigned char *)*READREQCOUNT);
	//ipb = (unsigned char **)malloc(sizeof(unsigned char *)*READREQCOUNT);
	//fault = (int *)malloc(sizeof(int)*READREQCOUNT);

	//for (i = 0; i < READREQCOUNT; i++){
		//mac[i] = (char *)malloc(sizeof(char)* 20);
		//router[i] = (char *)malloc(sizeof(char)* 20);
		//ip[i] = (char *)malloc(sizeof(char)* 20);
		//ipb[i] = (unsigned char *)malloc(sizeof(unsigned char)* 20);
		//routerip[i] = (char *)malloc(sizeof(char)* 20);
		//routeripb[i] = (unsigned char *)malloc(sizeof(unsigned char)* 20);
		//bv[i] = (char *)malloc(sizeof(char)* 20);
	//}

	mybd = &BACnetList[idev];
	mybd->GetMAC(iph.mac[0]);
	mybd->GetRouterMAC(iph.router[0]);
	iph.net[0] = mybd->GetNet();
	iph.obj[0] = TRlist[rid].GetBACnetObject();
	iph.inst[0] = TRlist[rid].GetInstance();
	mybd->GetIP(iph.ip[0]);
	mybd->GetRouterIP(iph.routerip[0]);
	iph.ipport[0] = mybd->GetIPPort();
	iph.routerport[0] = mybd->GetRouterPort();
	i = 0;
	iph.prop[0] = 81;  // out of service  
	iph.index[0] = -1;	// no index

	if(TRlist[rid].GetInitOOS() == 0){	// MAG 170327 add check for initially not set OOS
		iph.prty[0] = writePriorityLevel;
		sprintf_s(iph.bv[0], 20, "0");

		status.Format(L"Writing RESET value to device %d MAC ", TRlist[rid].GetDevice());
		status += iph.mac[0];
		status += " net = ";
		cs1.Format(L"%d", iph.net[0]);
		status += cs1;
		status += " router = ";
		status += iph.router[0];

		status += " obj = ";
		cs1.Format(L"%d", iph.obj[0]);
		status += cs1;
		status += " isnt = ";
		cs1.Format(L"%d", iph.inst[0]);
		status += cs1;
		status += " val = NULL";
		//cs1.Format(L"%f", nval);

		if ((mybd->GetConfigID() == 4) || (mybd->GetConfigID() == 2)){
			theApp.m_BACdlg->m_status.AddString(cs1);
			// always send reset to outofservice
			i = BACdll::writeObjProperty(1, iph.mac, iph.net, iph.router, iph.obj, iph.inst, iph.prop, iph.index, iph.prty, iph.bv, fault);
			
			sprintf_s(iph.bv[0], 20, "NULL");
			iph.prop[0] = 85;
			i = BACdll::writePVProperty(1, iph.mac, iph.net, iph.router, iph.obj, iph.inst, iph.prty, iph.bv, fault);
		} else {
			status += " IP = ";
			status += iph.ip[0][0];
			status == ".";
			status += iph.ip[0][1];
			status == ".";
			status += iph.ip[0][2];
			status == ".";
			status += iph.ip[0][3];
			// always send reset to outofservice
			i = BACdll::writeObjPropertyIPch(1, iph.mac, iph.ip, iph.ipport, iph.net, iph.router, iph.routerip, iph.routerport, iph.obj, iph.inst, iph.prop, iph.index, iph.prty, iph.bv, fault);

			sprintf_s(iph.bv[0], 20, "NULL");
			iph.prop[0] = 85;

			i = BACdll::writePVPropertyIP(1, iph.mac, iph.ip, iph.ipport, iph.net, iph.router, iph.routerip, iph.routerport, iph.obj, iph.inst, iph.prty, iph.bv, fault);
		}
	} else {
		status.Format(L"NOT writing RESET value to device %d MAC, leaving in original state out-of-service == 1", TRlist[rid].GetDevice());
		theApp.m_BACdlg->m_status.AddString(status);
	}

	/* MAG 160712 don't need to do report on reset
	if (strcmp(iph.bv[0], "Timeout on request") == 0)
	{
		status.Format(L"EVENT %d: Timeout on request.", rid);
		m_BACdlg->m_status.AddString(status);
		//i = 0;
		//return 0;
	}
	else {
		nval = atof(iph.bv[0]);
		TRlist[rid].SetValue(nval);
		//m_BACdlg->mybtm[rid].SetValue(nval);
		m_BACdlg->UpdateEvents();
	}

	if (TRlist[rid].GetRW() == 0)
	{
		status.Format(L"EVENT %d: Read Value: ", rid);
		status += iph.bv[0];
		m_BACdlg->m_status.AddString(status);
	}
	else {
		status.Format(L"EVENT %d: Write Value: ", rid);
		status += iph.bv[0];
		m_BACdlg->m_status.AddString(status);
	}

	if (evOut != NULL){
		cs1 = TRlist[rid].GetEventTime().Format("%c");
		fprintf(evOut, "EVENT REPORT: Event ID %d  Time %ls\n", rid, cs1.GetBuffer());
		if (TRlist[rid].GetRW() == 0){
			fprintf(evOut, "Read value: %s\n", iph.bv[0]);
			fprintf(evOut, "Read status: %d\n", i);
		}
		else {
			fprintf(evOut, "Write value: %s\n", iph.bv[0]);
			fprintf(evOut, "Write status: %d\n", i);
		}
		fprintf(evOut, "END REPORT\n* * * * * * *\n");
		fflush(evOut);

		/*cs1.Format(L"EVENT REPORT: Event ID %d  Time ", rid);
		cs1 += TRlist[rid].GetEventTime().Format("%c");
		evOut.Write(cs1,cs1.GetLength());
		if (TRlist[rid].GetRW() == 0){
		cs1.Format(L"\nRead value: %s\n", bv[0]);
		evOut.Write(cs1, cs1.GetLength());
		cs1.Format(L"\nRead status: %d\n", i);
		evOut.Write(cs1, cs1.GetLength());
		} else {
		cs1.Format(L"\Write value: %s\n", bv[0]);
		evOut.Write(cs1, cs1.GetLength());
		cs1.Format(L"\Write status: %d\n", i);
		evOut.Write(cs1, cs1.GetLength());
		}
		evOut.Write("END REPORT\n* * * * * * *\n",47);* /
	}*/

	//status.Format(L"Return value is %d", i);
	//m_BACdlg->m_status.AddString(status);

	// return value of 1 means success
	/*if (i == 1){
	nval = atof(bv[0]);
	TRlist[rid].SetValue(nval);
	//m_BACdlg->mybtm[rid].SetValue(nval);
	m_BACdlg->UpdateEvents();
	}*/
	return 1;
}  // end RunReset


// Sets the configID variable
int 
BACdev::SetConfigID(int nid)
{
	if (nid < 0)	return 0;
	if (nid > 4)	return 0;
	configID = nid;
	return 1;
}


// Returns the value of ConfigID
int 
BACdev::GetConfigID()
{
	return configID;
}

// Returns the value of ConfigID
//0:IP/rIP, 1: MAC/rIP, 2: MAC/rMAC, 3: IP only, 4: MAC only
int
BACdev::AutoConfigID()
{
	if (strlen(routermac) == 0){		//No router, mode 3 or 4
		if (ip[0] == 0) configID = 4;	// No router, Ethernet device mode 4
		else configID = 3;				// No router, UDP/IP device mode 3
	}
	else if(routerip[0] == 0) {			// has Ethernet router, Ethernet device mode 2
		configID = 2;
	}
	else if (ip[0] == 0) { // mode 1
		configID = 1;					// UPD/IP router, UDP/IP device
	}
	else configID = 0;
	return configID;
}

int 
BACdev::IP_from_string(char *cpin, unsigned char *ip){
	char *cp;
	int i;
	if (cpin == NULL) return(0);
	if (ip == NULL) return(0);
	if (strlen(cpin) < 7) return(0);  // can't be shorter
	cp = cpin;
	for (i = 0; (i<4) && (cp != NULL); i++){
		ip[i] = (unsigned char)atoi(cp);
		cp = strchr(cp, '.');
		if (cp != NULL) cp++;
	}

	return(1);
}

int 
CBACnetTestModuleApp::DeleteTask(int rid)
{
	CString cs1;
	//std::vector<TimedRequest>::iterator tri = std::remove(TRlist.begin(), TRlist.end(), rid);
	
	if (rid > TRlist.size()) return 0;
	if (rid < 0) return 0;

	//tri = std::remove(TRlist.begin(), TRlist.end(), rid);
	TRlist.erase(TRlist.begin() + rid);
	if (m_BACdlg->DisplayLineStart > TRlist.size() - 10)
	{
		m_BACdlg->DisplayLineStart--;
	}
	m_BACdlg->UpdateEvents();
	//m_BACdlg->mybtm.erase(m_BACdlg->mybtm.begin() + rid);
	cs1.Format(L"Deleted task %d at user command.", rid);
	m_BACdlg->m_status.AddString(cs1);

	return 1;
}

int 
CBACnetTestModuleApp::AddTask()
{
	return 1;
}


int 
TimedRequest::SetComment(CString ncomment)
{
	comment = ncomment;
	return 1;
}


CString 
TimedRequest::GetComment()
{
	return comment;
}


int 
CBACnetTestModuleApp::SaveToFile(char *opname)
{
	int i;
	int j;
	int fpr;
	int fpv;

	//CString cs1;
	CString cs2;
	std::string ss1;
	std::string ss2;
	//LPCTSTR lchar;
	char nodedata[100];
	//char tempstr[100];
	unsigned char ip[4];
	xml_element *x1;		// devices or events
	xml_element *BTMroot;
	xml_element *curnode;	// current device or event
	xml_element *subnode;	// subnode of device or event
	FILE *lopf;
	double varVal;
	//struct tm ltm;			// local time
	//struct tm gtm;			// global time
	BTMroot = filex.addElement(filex.getRoot(), "FPTM");
	if (BTMroot == NULL) {
		BTMroot = filex.addElement(filex.getRoot(), "BTM");
	}
	if (BTMroot == NULL) {
		theApp.m_BACdlg->m_status.AddString(L"Error saving file- no root node.");
		return EXIT_FAILURE;
	}

	while (BTMroot->subelement != NULL)
	{
		filex.deleteElement(BTMroot->subelement);
	}

	//	DEVICES
	if (BACnetList.size() > 0){
		x1 = filex.addElement(BTMroot, "devices");
		if (x1->subelement == NULL){	// might already be formed
			filex.addprop(x1, "delete", "1");

			filex.addprop(x1, "size", BACnetList.size());
			for (i = 0; i < BACnetList.size(); i++){
				curnode = filex.createElement(x1, "device");  // curnode is the device node
				filex.addprop(curnode, "id", BACnetList[i].GetIndex());	// save the index

				BACnetList[i].GetMAC(nodedata);
				filex.addprop(curnode, "mac", nodedata);

				BACnetList[i].GetIP(ip);
				if (ip[0] > 0){
					sprintf_s(nodedata, 50, "%d.%d.%d.%d", ip[0], ip[1], ip[2], ip[3]);
					filex.addprop(curnode, "ip", nodedata);
					filex.addprop(curnode, "ipport", BACnetList[i].GetIPPort());
				}

				filex.addprop(curnode, "net", BACnetList[i].GetNet());

				BACnetList[i].GetRouterMAC(nodedata);
				if (strlen(nodedata) > 0)
					filex.addprop(curnode, "routermac", nodedata);

				BACnetList[i].GetRouterIP(ip);
				if (ip[0] > 0){
					sprintf_s(nodedata, 50, "%d.%d.%d.%d", ip[0], ip[1], ip[2], ip[3]);
					filex.addprop(curnode, "routerip", nodedata);

					filex.addprop(curnode, "routeripport", BACnetList[i].GetRouterPort());
				}

				filex.addprop(curnode, "configID", BACnetList[i].GetConfigID());

				BACnetList[i].GetDeviceLabel(nodedata);
				if (strlen(nodedata) > 0){
					filex.addprop(curnode, "label", nodedata);
				}
			}
		}
	}	// end DEVICES

	// MAG add VARIABLES section
	// VARIABLES
	if (VARlist.size() > 0) {
		x1 = filex.createElement(BTMroot, "variables");
		filex.addprop(x1, "delete", "1");

		for (i = 0; i < VARlist.size(); i++) {
			subnode = filex.createElement(x1, "var");
			VARlist[i].GetLabel(nodedata);
			curnode = filex.createElement(subnode, "label", nodedata);
			varVal = VARlist[i].GetValue();
			curnode = filex.createElement(subnode, "value", varVal);
		}
	}

	// EVENTS add events in TRlist
	if (TRlist.size() > 0){
		x1 = filex.createElement(BTMroot, "events");
		filex.addprop(x1, "size", TRlist.size());
		filex.addprop(x1, "delete", "1");
		if(TRlistRepeat == 1) filex.addprop(x1, "repeat", "1");

		for (i = 0; i < TRlist.size(); i++)	{
			subnode = filex.createElement(x1, "event");
			filex.addprop(subnode, "id", i);

			ss1 = "bacdevice";
			cs2.Format(L"%d", TRlist[i].GetDevice());
			ss2 = CStringA(cs2);
			curnode = filex.createElement(subnode, &ss1, &ss2);

			// 2015-04-12T18:51:19+00:00 ISO 8601 format
			//TRlist[i].GetEventTime().GetLocalTm(&ltm);
			//TRlist[i].GetEventTime().GetGmtTm(&gtm);
			//j = ltm.tm_hour - gtm.tm_hour;
			cs2 = TRlist[i].GetEventTime().Format("%Y-%m-%dT%H:%M:%S");

			ss2 = CStringA(cs2);
			ss1 = "eventTime";
			curnode = filex.createElement(subnode, &ss1, &ss2);

			ss1 = "object";
			j = TRlist[i].GetBACnetObject();
			switch (j) {
				case 0: cs2 = "AI"; break;
				case 1: cs2 = "AO"; break;
				case 2: cs2 = "AV"; break;
				case 3: cs2 = "BI"; break;
				case 4: cs2 = "BO"; break;
				case 5: cs2 = "BV"; break;
				case 13: cs2 = "MI"; break;
				case 14: cs2 = "MO"; break;
				case 19: cs2 = "MV"; break;
				default: cs2 = "UNK";
			}

			//cs2.Format(L"%d", TRlist[i].GetBACnetObject());
			ss2 = CStringA(cs2);
			curnode = filex.createElement(subnode, &ss1, &ss2);

			ss1 = "instance";
			cs2.Format(L"%d", TRlist[i].GetInstance());
			ss2 = CStringA(cs2);
			curnode = filex.createElement(subnode, &ss1, &ss2);

			ss1 = "readwrite";
			cs2.Format(L"%d", TRlist[i].GetRW());
			ss2 = CStringA(cs2);
			curnode = filex.createElement(subnode, &ss1, &ss2);

			ss1 = "value";
			cs2.Format(L"%f", TRlist[i].GetValue());
			ss2 = CStringA(cs2);
			curnode = filex.createElement(subnode, &ss1, &ss2);

			fpv = TRlist[i].GetFPV();
			if (fpv > -1) {
				VARlist[fpv].GetLabel(nodedata);
				curnode = filex.createElement(subnode, "var",nodedata);
				//filex.createElement(curnode, "label", nodedata);
				fpr = TRlist[i].GetFPVRelate();
				if (fpr > 0) {  // NOTE- these are children of subnode, not curnode
					filex.createElement(subnode, "operator", fpr);
					if(TRlist[i].GetFPVModvar() == -1) filex.createElement(subnode, "modvalue", TRlist[i].GetFPVValue());
					else {
						j = TRlist[i].GetFPVModvar();
						VARlist[j].GetLabel(nodedata);
						curnode = filex.createElement(subnode, "modvar", nodedata);
					}
				}
			}

			ss1 = "comment";
			cs2 = TRlist[i].GetComment();
			ss2 = CStringA(cs2);
			curnode = filex.createElement(subnode, &ss1, &ss2);
		}
	}	// end EVENTS

	// write PRIORITY
	x1 = filex.createElement(BTMroot, "priorityLevel",writePriorityLevel);

	// write SEND OUT-OF-SERVICE
	x1 = filex.createElement(BTMroot, "OutOfService");
	if (x1 != NULL){
		curnode = filex.createElement(x1, "AI", sendOutOfService[AI]);
		curnode = filex.createElement(x1, "AO", sendOutOfService[AO]);
		curnode = filex.createElement(x1, "AV", sendOutOfService[AV]);
		curnode = filex.createElement(x1, "BI", sendOutOfService[BI]);
		curnode = filex.createElement(x1, "BO", sendOutOfService[BO]);
		curnode = filex.createElement(x1, "BV", sendOutOfService[BV]);
		curnode = filex.createElement(x1, "MI", sendOutOfService[BI]);
		curnode = filex.createElement(x1, "MO", sendOutOfService[BO]);
		curnode = filex.createElement(x1, "MV", sendOutOfService[BV]);
	}

	// write SAVE FILE if used
	if (evOut != NULL) {
		x1 = filex.createElement(BTMroot, "LogFile",evOutLabel);
	}
	//lchar = opname.GetBuffer();
	//opf = fopen(opname, "w");
	fopen_s(&lopf, opname, "w");
	if (lopf != NULL){
		filex.print_token(BTMroot, lopf);
		fclose(lopf);
	} else {
		return EXIT_FAILURE;
	}

	return EXIT_SUCCESS;
}

// Enter devices, variables, and events list from a file
int 
CBACnetTestModuleApp::ReadFromFile(char *ipname)
{
	xml_element *x1 = NULL;		// devices or events
	xml_element *BTMroot = NULL;
	//xml_element *curnode;	// current device or event
	xml_element *subnode = NULL;	// subnode of device or event
	xml_element *subnode2 = NULL;	// subnode of device or event
	xml_element *evnode = NULL;	// event/device node
	xml_props	*myprop = NULL;
	int deviceID=0;	// used as array index, for device currently being read
	CString mac;
	CString rmac;
	char ch1[MAX_PATH];		// used for misc and for save file
	//int cid;				// config ID
	//int ipport;
	//int rport;
	//int net;
	//int ip[4];
	//int rip[4];
	int bool1;
	int i;
	double di;
	std::stringstream convert;	// used to convert strings to ints
	TimedRequest mtr;  // MAG add 180628- modify events so that this is added, instead of resizing, etc.
	BACdev	bvar;	// used to add BACnet devices
	FPvar	mvar("var1");
	int errorsFound = 0;	// MAG 180703 used to indicate if errors were found, used at end of sub for status

	FILE *lopf;
	int devCount;			// number of devices indicated in file
	int devRead=0;			// number of devices actually read so far
	int varCount=0;			// number of variables actually read so far
	int	hasValueNode;		// used for error checking when reading event variables
	int hasOperatorNode;	// used for error checking when reading event variables

	//opf = fopen(ipname, "r");
	fopen_s(&lopf, ipname, "r");
	if (lopf != NULL){
		filex.deleteElement(filex.getRoot());
		filex.read_xml_file(lopf);
		fclose(lopf);
	} else {
		return 0;
	}

	mac.Format(L"Reading Events file '%S'",ipname);
	m_BACdlg->m_status.AddString(mac);

	BTMroot = filex.element_by_name(filex.getRoot(), "FPTM");
	if (BTMroot == NULL) BTMroot = filex.element_by_name(filex.getRoot(), "BTM");	// keep for backwards compatibility
	if (BTMroot == NULL) {
		m_BACdlg->m_status.AddString(L"ERROR- input file is not valid.");
		return 0;
	}

	// READ IN DEVICES
	try{
		x1 = filex.element_by_name(BTMroot, "devices");
		// MAG NOTE- getprop returns NULL if x1 is NULL
		myprop = filex.getprop(x1, "delete");	// MAG 160705 changed from "reset"
		if (myprop != NULL){
			if (myprop->data.compare("1") == 0)
				BACnetList.clear();
		}
		// MAG using a while loop so we can gracefully exit this part if needed (due to an error) and continue to events.
		while (x1 != NULL){
			//myprop = filex.getprop(x1, "size");
			//if (myprop == NULL) break;	// might just be events in this file
			//devCount = atoi(myprop->data.c_str());
			//BACnetList.resize(devCount);

			subnode = filex.element_by_name(x1, "device");
			while (subnode != NULL){
				//if (deviceID >= BACnetList.size()){	// i.e. if deviceID is 7, BACnetList needs to be 8 long
				//	BACnetList.resize(deviceID + 1, 0);
				//}
				myprop = filex.getprop(subnode, "id");	// read the index from file
				if (myprop == NULL) myprop = filex.getprop(subnode, "ID");
				if (myprop == NULL) {
					m_BACdlg->m_status.AddString(L"ERROR reading id: node not found");
					return(0);
				}
				i = atoi(myprop->data.c_str());
				//BACnetList[deviceID].SetIndex(i);
				bvar.SetIndex(i);
				// find the correct index in array
				//for (i = 0; i < BACnetList.size(); i++){
				//	if (BACnetList[i].GetIndex() == deviceID){
				//		deviceID = i;
				//		break;
				//	}
				//}

				//if (deviceID < 0) deviceID = 0;
				//if (deviceID >= devCount) deviceID = devCount - 1;

				myprop = filex.getprop(subnode, "mac");
				if (myprop == NULL) myprop = filex.getprop(subnode, "MAC");
				if (myprop == NULL){
					m_BACdlg->m_status.AddString(L"ERROR reading input file: MAC address not found");
					return(0);
				}
				sprintf_s(ch1, 50, "%s", myprop->data.c_str());
				//BACnetList[deviceID].SetMAC(ch1);
				bvar.SetMAC(ch1);

				myprop = filex.getprop(subnode, "ip");
				if(myprop == NULL) myprop = filex.getprop(subnode, "IP");
				if (myprop != NULL){	// MAG 160318 add check for NULL
					sprintf_s(ch1, 50, "%s", myprop->data.c_str());
					//BACnetList[deviceID].SetIP(ch1);
					bvar.SetIP(ch1);

					myprop = filex.getprop(subnode, "ipport");
					if (myprop == NULL) myprop = filex.getprop(subnode, "IPPORT");
					if (myprop != NULL) {
						sprintf_s(ch1, 50, "%s", myprop->data.c_str());
						//BACnetList[deviceID].SetIPPort(ch1);
						bvar.SetIPPort(ch1);
					} else bvar.SetIPPort("0xBAC0");//BACnetList[deviceID].SetIPPort("0xBAC0");
				} else {
					//BACnetList[deviceID].SetIP("0.0.0.0");
					//BACnetList[deviceID].SetIP("");
					//BACnetList[deviceID].SetIPPort(0);
					bvar.SetIP("");
					bvar.SetIPPort(0);
				}

				myprop = filex.getprop(subnode, "net");
				if (myprop == NULL) myprop = filex.getprop(subnode, "NET");
				if (myprop == NULL){
					strcpy_s(ch1, "0");
				} else {
					sprintf_s(ch1, 50, "%s", myprop->data.c_str());
				}
				//BACnetList[deviceID].SetNet(ch1);
				bvar.SetNet(ch1);

				myprop = filex.getprop(subnode, "routermac");
				if (myprop == NULL) myprop = filex.getprop(subnode, "routerMAC");
				if (myprop == NULL) myprop = filex.getprop(subnode, "ROUTERMAC");
				if (myprop != NULL){
					sprintf_s(ch1, 50, "%s", myprop->data.c_str());
					//BACnetList[deviceID].SetRouterMAC(ch1);
					bvar.SetRouterMAC(ch1);
				} else {
					//BACnetList[deviceID].SetRouterMAC("");
					bvar.SetRouterMAC("");
				}

				myprop = filex.getprop(subnode, "routerip");
				if (myprop == NULL) myprop = filex.getprop(subnode, "routerIP");
				if (myprop == NULL) myprop = filex.getprop(subnode, "ROUTERIP");
				if (myprop != NULL){
					sprintf_s(ch1, 50, "%s", myprop->data.c_str());
					//BACnetList[deviceID].SetRouterIP(ch1);
					bvar.SetRouterIP(ch1);
				}

				myprop = filex.getprop(subnode, "routeripport");
				if (myprop == NULL) myprop = filex.getprop(subnode, "routerIPport");
				if (myprop == NULL) myprop = filex.getprop(subnode, "ROUTERIPPORT");
				if (myprop != NULL){
					sprintf_s(ch1, 50, "%s", myprop->data.c_str());
					//BACnetList[deviceID].SetRouterPort(ch1);
					bvar.SetRouterPort(ch1);
				}

				myprop = filex.getprop(subnode, "configID");
				if (myprop == NULL) myprop = filex.getprop(subnode, "configid");
				if (myprop == NULL) myprop = filex.getprop(subnode, "CONFIGID");
				if (myprop != NULL) {
					sprintf_s(ch1, 50, "%s", myprop->data.c_str());
					i = strtol(ch1, NULL, 10);
					//BACnetList[deviceID].SetConfigID(i);
					bvar.SetConfigID(i);
				} else {
					//i = BACnetList[deviceID].AutoConfigID();
					i = bvar.AutoConfigID();
				}

				myprop = filex.getprop(subnode, "label");
				if (myprop == NULL) myprop = filex.getprop(subnode, "LABEL");
				if (myprop != NULL){
					sprintf_s(ch1, 50, "%s", myprop->data.c_str());
					//BACnetList[deviceID].SetDeviceLabel(ch1);
					bvar.SetDeviceLabel(ch1);
				} else {
					sprintf_s(ch1, 50, "Device%02d", bvar.GetIndex());
					bvar.SetDeviceLabel(ch1);
				}


				/*
				filex.addprop(curnode, "mac",nodedata );
				filex.addprop(curnode, "ip", nodedata);
				filex.addprop(curnode, "ipport", BACnetList[i].GetIPPort());
				filex.addprop(curnode, "net", BACnetList[i].GetNet());
				filex.addprop(curnode, "routermac", nodedata);
				filex.addprop(curnode, "routerip", nodedata);
				filex.addprop(curnode, "routeripport", BACnetList[i].GetRouterPort());
				filex.addprop(curnode, "configID", BACnetList[i].GetConfigID());
				*/

				//BACnetList.push_back(BACdev());
				//mac.Format(L"  Add BACnet device %d", deviceID);
				//m_BACdlg->m_status.AddString(mac);

				BACnetList.push_back(bvar);
				subnode = subnode->next;
				deviceID++;
			}
			x1 = NULL;
		}
	}
	catch(...){
		m_BACdlg->m_status.AddString(L"Error Reading Devices!  Please review the devices in the input file for format.");
		errorsFound++;
	}
	devCount = BACnetList.size();

	//time conversion from 
	//http://arsenmk.blogspot.com/2014/07/converting-string-to-datetime-and-vice.html
	static const std::string dateTimeFormat( "%Y-%m-%dT%H:%M:%S" );
	std::stringstream ss;// dateTime is a std::wstring { dateTime };
	std::tm dt;

	// READ IN VARIABLES MAG 180702
	try {
		x1 = filex.element_by_name(BTMroot, "variables");

		if (x1 != NULL) {
			myprop = filex.getprop(x1, "delete");
			if (myprop != NULL) {
				if (myprop->data.compare("1") == 0)
					VARlist.clear();
			}
			varCount = VARlist.size();

			subnode = filex.element_by_name(x1, "var");
			while (subnode != NULL) {
				// read label
				evnode = filex.element_by_name(subnode, "label");
				if (evnode != NULL) {
					sprintf_s(ch1, 50, "%s", evnode->data.c_str());
					mvar.SetLabel(ch1);
				} else {
					//if (subnode->data.length() > 0) { // MAG 190809- allow var label to be written directly in <var> mode
					//	sprintf_s(ch1, 50, "%s", subnode->data.c_str());
					//	mvar.SetLabel(ch1);
					//} else {
						sprintf_s(ch1, 50, "var%02d", varCount);
						mvar.SetLabel(ch1);
						mac.Format(L"NOTE- Variable was declared with no name.  Using default name '%S'", ch1);
						m_BACdlg->m_status.AddString(mac);
					//}
				}

				// read value if present
				evnode = filex.element_by_name(subnode, "value");
				if (evnode != NULL) {
					sprintf_s(ch1, 50, "%s", evnode->data.c_str());
					mvar.SetValue(ch1);
				} else {
					mvar.SetValue((double)0);  // if value has been set by previous iteraton
				}

				subnode = subnode->next;
				VARlist.push_back(mvar);
			}
		} // end check for NULL
	}	// end try
	catch (...) {
		m_BACdlg->m_status.AddString(L"Error Reading Variables!  Please review the variables in the input file for format.");
		errorsFound++;
	}


	// READ IN EVENTS
	deviceID = 0;
	try{
		x1 = filex.element_by_name(BTMroot, "events");

		if (x1 != NULL){
			myprop = filex.getprop(x1, "delete");	// MAG 160705 added to events node
			if (myprop != NULL){
				if (myprop->data.compare("1") == 0)
					TRlist.clear();
			}
			myprop = filex.getprop(x1, "reset");	// MAG reset was used originally, but repeat makes more sense.
			if (myprop == NULL) myprop = filex.getprop(x1, "repeat");
			if (myprop == NULL){
				TRlistRepeat = 0;
				m_BACdlg->m_status.AddString(L"Note- Repeat not set.  Events in file will only run one time.");
			} else {
				TRlistRepeat = atoi(myprop->data.c_str());
				if (TRlistRepeat > 0){
					mac.Format(L"Settings Change: Event loop WILL loop.", i);
					m_BACdlg->m_status.AddString(mac);
				}
			}
			m_BACdlg->SetRepeatEventListMenu();

			devCount = TRlist.size();
			/*
			myprop = filex.getprop(x1, "size");
			if (myprop == NULL){
				devCount = 1;	// 
				//return 0;
			} else {
				devCount = atoi(myprop->data.c_str());
			}*/
			//TRlist.resize(devCount+1);
			evnode = filex.element_by_name(x1, "event");
			while (evnode != NULL){
				/*  // MAG 161013 remove use of device id parameter, now just uses as an index
				NOTE- id parameter is not even read by FPTM, it's just for user convenience when editing XML file
				myprop = filex.getprop(subnode, "id");
				if (myprop != NULL){
					deviceID = atoi(myprop->data.c_str());
				}
				else {
					m_BACdlg->m_status.AddString(L"Error- read event with no ID, please review settings file for errors.");
					subnode = subnode->next;
					continue;
				}*/

				// MAG 180628 comment out
				//if (deviceID >= TRlist.size()){
				//	TRlist.resize(deviceID + 1);
				//}

				bool1 = 0;
				subnode = filex.element_by_name(evnode, "bacdevice");
				if (subnode != NULL){
					// MAG this appears to not be setting the correct value
					i = atoi(subnode->data.c_str());	// read index value of bacdev, then find position in array
					for (int ii = 0; ii < BACnetList.size(); ii++){
						if (BACnetList[ii].GetIndex() == i){
							i = ii;
							bool1 = 1;  // found it!
							break;
						}
					}
					if (bool1 == 0) {
						m_BACdlg->m_status.AddString(L"Error- In device setting for event, device not found.");
						i = 0;
						errorsFound++;
					}
					//TRlist[deviceID].SetDevice(i);
					mtr.SetDevice(i);
				} else {
					m_BACdlg->m_status.AddString(L"Error- Find event with no device setting, please review settings file for errors.  Setting to device 0.");
					//TRlist[deviceID].SetDevice(0);
					mtr.SetDevice(0);
					errorsFound++;
				}

				subnode = filex.element_by_name(evnode, "eventTime");
				if (subnode != NULL){
					ss.clear();
					ss << subnode->data.c_str();
					ss >> std::get_time(&dt, dateTimeFormat.c_str());
					//TRlist[deviceID].SetEventTime(&dt);
					mtr.SetEventTime(&dt);
				} else {
					//TRlist[deviceID].SetEventTime(NULL);	// sets to now
					mtr.SetEventTime(NULL);
				}

				subnode = filex.element_by_name(evnode, "object");
				if (subnode != NULL){
					if (subnode->data[0] > '9') {  // entered as AI or MV or similar text
						// MAG eval for "AI", "bo", etc.
						switch (subnode->data[0]) {
							case 'a':
							case 'A': i = 0; break;  // 
							case 'b':
							case 'B': i = 3; break;  // 
							case 'm':
							case 'M': i = 13; break;  // 
							default:
								i = 0;
								m_BACdlg->m_status.AddString(L"Error- Find event with BACnet object type not specified correctly.  Setting to AI.");
								errorsFound++;
							break;
						}
						switch (subnode->data[1]) {
							case 'i':
							case 'I': break;	// need this to avoid error message below
							case 'o':
							case 'O': i++; break;
							case 'v':
							case 'V': if (i == 13) i = 19; // check for MSV
									  else i += 2;
									  break;
							default:
								m_BACdlg->m_status.AddString(L"Error- Find event with BACnet object type not specified correctly.  Setting to AI.");
								errorsFound++;
								break; // leave as AI
						}
					} else  i = atoi(subnode->data.c_str());// read number directly

					//TRlist[deviceID].SetBACnetObject(i);
					mtr.SetBACnetObject(i);
				} else {
					m_BACdlg->m_status.AddString(L"Error- Find event with no BACnet object type, please review settings file for errors.  Setting to AI.");
					//TRlist[deviceID].SetBACnetObject(0);
					mtr.SetBACnetObject(0);
					errorsFound++;
				}

				subnode = filex.element_by_name(evnode, "instance");
				if (subnode != NULL){
					i = atoi(subnode->data.c_str());
					//TRlist[deviceID].SetInstance(i);
					mtr.SetInstance(i);
				} else {
					m_BACdlg->m_status.AddString(L"Error- Find event with no object instance, please review settings file for errors.  Setting to 0.");
					//TRlist[deviceID].SetInstance(0);
					mtr.SetInstance(0);
					errorsFound++;
				}

				subnode = filex.element_by_name(evnode, "readwrite");
				if (subnode != NULL){
					// MAG 200506 add capability to use r or w, instead of 0 or 1
					switch (subnode->data.at(0))
					{
					case '0':	// read value
					case 'r':
					case 'R':
						mtr.SetRW(0);
						break;
					case '1':	// write value
					case 'w':
					case 'W':
						mtr.SetRW(1);
						break;
					case '2':	// reset value
						mtr.SetRW(2);
						break;
					default:
						m_BACdlg->m_status.AddString(L"Error- Find event with invalid read/write, please review settings file for errors.  Setting to 0.");
						mtr.SetRW(0);
						errorsFound++;
						break;
					}

					// MAG 200506 comment out when added above
					//i = atoi(subnode->data.c_str());
					//mtr.SetRW(i);
				} else {
					//TRlist[deviceID].SetRW(0);	// default to read
					mtr.SetRW(0);
				}

				subnode = filex.element_by_name(evnode, "value");
				if (subnode != NULL){
					di = atof(subnode->data.c_str());
					//TRlist[deviceID].SetValue(di);
					mtr.SetValue(di);
				} else {
					//TRlist[deviceID].SetValue(0);
					mtr.SetValue(0);
				}

				subnode = filex.element_by_name(evnode, "scaleFactor");
				if (subnode != NULL) {
					di = atof(subnode->data.c_str());
					//TRlist[deviceID].SetScaleFactor(di);
					mtr.SetScaleFactor(di);
					//TRlist[deviceID].SetScaleAO(1);
					mtr.SetScaleAO(1);
				} else {
					mtr.SetScaleFactor(1);
					mtr.SetScaleAO(0);
				}

				subnode = filex.element_by_name(evnode, "comment");
				if (subnode != NULL){
					mac = subnode->data.c_str();  // reusing mac
					//TRlist[deviceID].SetComment(mac);
					mtr.SetComment(mac);
				} else {
					mac = "";
					mtr.SetComment(mac);
				}

				subnode = filex.element_by_name(evnode, "var");
				if (subnode != NULL) {
					// read label
					subnode2 = filex.element_by_name(subnode, "label");
					// find matching VAR, set index
					if (subnode2 == NULL) {
						if (subnode->data.length() > 0)
							subnode2 = subnode; // MAG 190809 allow variable name to be saved in <var>, deprecate <label>
					}
					i = 0;
					if (subnode2 != NULL) {
						sprintf_s(ch1, 50, "%s", subnode2->data.c_str());
						std::vector<FPvar>::iterator it;
						for (it = VARlist.begin(); it != VARlist.end(); it++)
						{
							if (it->IsVar(ch1)) {
								mtr.SetFPV(i);	// save index to variable
								i = -1;
								break;
							}
							i++;
						}
					} else {
						m_BACdlg->m_status.AddString(L"Error- Find event with missing variable label, please review settings file for errors.");
						errorsFound++;
					}
					if (i != -1) {
						mac.Format(L"Error- Find event with invalid variable reference (variable '%S' not declared), please review settings file for errors.",ch1);
						m_BACdlg->m_status.AddString(mac);
						errorsFound++;
					}

					// read value if present
					subnode = filex.element_by_name(evnode, "modvalue");
					if(subnode == NULL) subnode = filex.element_by_name(evnode, "value");
					if(subnode != NULL) {
						sprintf_s(ch1, 50, "%s", subnode->data.c_str());
						di = atof(ch1);
						mtr.SetFPVValue(di);
						hasValueNode = 1;  // for has value node
					} else {
						mtr.SetFPVValue((double)0);
						hasValueNode = 0;  // for has no value node
					}

					// read mod var if present
					subnode = filex.element_by_name(evnode, "modvar");
					if (subnode != NULL) {
						sprintf_s(ch1, 50, "%s", subnode->data.c_str());
						i = 0;
						std::vector<FPvar>::iterator it;
						for (it = VARlist.begin(); it != VARlist.end(); it++){
							if (it->IsVar(ch1)) {
								mtr.SetFPVModvar(i);	// save index to variable
								i = -1;
								break;
							}
							i++;
						}


						hasValueNode += 2;  // for has value node
					}
					
					// read operator if present
					subnode = filex.element_by_name(evnode, "operator");
					if (subnode != NULL) {
						// variable relation to value: 1:add 2:subtract 3:multiply 4:divide by 5:set to
						hasOperatorNode = 1;
						sprintf_s(ch1, 50, "%s", subnode->data.c_str());
						switch (ch1[0]){
							case '1':
							case '+': mtr.SetFPVOperator(1); break;
							case '2':
							case '-': mtr.SetFPVOperator(2); break;	// var - modvalue
							case '3':
							case 'x':
							case '*': mtr.SetFPVOperator(3); break;
							case '4':
							case '/': mtr.SetFPVOperator(4); break;	// var / modvalue
							case '5': mtr.SetFPVOperator(5); break;	// this is subtraction with the order reversed, modvalue - var
							case '6': mtr.SetFPVOperator(6); break; // this is division with the order reversed, modvalue / var
							default:
								mac.Format(L"Error- Find event with invalid operator ('%S'), please review settings file for errors.", ch1);
								m_BACdlg->m_status.AddString(mac);
								errorsFound++;
								mtr.SetFPVOperator(0); break;
						}
						if (mtr.GetRW() == 0) {
							mac.Format(L"Note- Find read event variable with operator node.  This may indicate a configuration error.", ch1);
							errorsFound++;  // just a note, but should be indicated
						}
					} else {
						hasOperatorNode = 0;
						mtr.SetFPVOperator(0);  // resets if value has been set by previous iteraton
					}
					if (hasOperatorNode && !hasValueNode) {  // has value node but no operator node
						mac.Format(L"Note- Find event variable with operator node but no value node.  This may indicate a configuration error.", ch1);
						errorsFound++;  // just a note, but should be indicated
					}
				} else {
					mtr.SetFPV(-1);// end if var node != NULL
					mtr.SetFPVOperator(0);
					mtr.SetFPVValue((double)0);
				}

				//mac.Format(L"  Add Event %d", deviceID);
				//m_BACdlg->m_status.AddString(mac);
				TRlist.push_back(mtr);
				evnode = evnode->next;
				deviceID++;
			}
		}
	}
	catch (...){
		m_BACdlg->m_status.AddString(L"Error Reading Events!  Please review the events in the input file for format.");
		errorsFound++;
	}

	// READ IN PRIORITY LEVEL
	x1 = filex.element_by_name(BTMroot, "priorityLevel");
	if (x1 != NULL){
		//myprop = filex.getprop(x1, "level");	// MAG reset was used originally, but repeat makes more sense.
		//if (myprop == NULL){
		//	mac.Format(L"ERROR in event script file- Priority tag found but without level property, please check configuration - Priority Level not changed.", i);
		//	m_BACdlg->m_status.AddString(mac);
		//}
		//else {
		i = atoi(x1->data.c_str());
			//i = atoi(myprop->data.c_str());
			if ((i < 0) || (i > 16)){
				mac.Format(L"ERROR in event script file- Priority Level in file is %d - Priority Level not changed.", i);
				m_BACdlg->m_status.AddString(mac);
				errorsFound++;
			} else {	// it's ok!
				writePriorityLevel = i;
				mac.Format(L"Settings Change: Priority Level set to %d.", i);
				m_BACdlg->m_status.AddString(mac);
			}
		//}
	}

	// READ IN SEND OUT-OF-SERVICE
	x1 = filex.element_by_name(BTMroot, "OutOfService");
	if(x1 == NULL) 	x1 = filex.element_by_name(BTMroot, "outOfService"); // preferred, to be consistent
	if (x1 != NULL){
		// AI
		evnode = filex.element_by_name(x1, "ai");
		if (evnode == NULL)evnode = filex.element_by_name(x1, "AI");
		if (evnode != NULL){
			i = atoi(evnode->data.c_str());
			sendOutOfService[AI] = i;
			mac.Format(L"Settings Change: Send out-of-service for AI set to %d.", i);
			m_BACdlg->m_status.AddString(mac);
		}
		// AO
		evnode = filex.element_by_name(x1, "ao");
		if (evnode == NULL)evnode = filex.element_by_name(x1, "AO");
		if (evnode != NULL){
			i = atoi(evnode->data.c_str());
			sendOutOfService[AO] = i;
			mac.Format(L"Settings Change: Send out-of-service for AO set to %d.", i);
			m_BACdlg->m_status.AddString(mac);
		}
		// AV
		evnode = filex.element_by_name(x1, "av");
		if (evnode == NULL)evnode = filex.element_by_name(x1, "AV");
		if (evnode != NULL){
			i = atoi(evnode->data.c_str());
			sendOutOfService[AV] = i;
			mac.Format(L"Settings Change: Send out-of-service for AV set to %d.", i);
			m_BACdlg->m_status.AddString(mac);
		}

		// BI
		evnode = filex.element_by_name(x1, "bi");
		if (evnode == NULL)evnode = filex.element_by_name(x1, "BI");
		if (evnode != NULL){
			i = atoi(evnode->data.c_str());
			sendOutOfService[BI] = i;
			mac.Format(L"Settings Change: Send out-of-service for BI set to %d.", i);
			m_BACdlg->m_status.AddString(mac);
		}
		// BO
		evnode = filex.element_by_name(x1, "bo");
		if (evnode == NULL)evnode = filex.element_by_name(x1, "BO");
		if (evnode != NULL){
			i = atoi(evnode->data.c_str());
			sendOutOfService[BO] = i;
			mac.Format(L"Settings Change: Send out-of-service for BO set to %d.", i);
			m_BACdlg->m_status.AddString(mac);
		}
		// BV
		evnode = filex.element_by_name(x1, "bv");
		if (evnode == NULL)evnode = filex.element_by_name(x1, "BV");
		if (evnode != NULL){
			i = atoi(evnode->data.c_str());
			sendOutOfService[BV] = i;
			mac.Format(L"Settings Change: Send out-of-service for BV set to %d.", i);
			m_BACdlg->m_status.AddString(mac);
		}

		// MI
		evnode = filex.element_by_name(x1, "mi");
		if (evnode == NULL)evnode = filex.element_by_name(x1, "MI");
		if (evnode != NULL){
			i = atoi(evnode->data.c_str());
			sendOutOfService[MSI] = i;
			mac.Format(L"Settings Change: Send out-of-service for MI set to %d.", i);
			m_BACdlg->m_status.AddString(mac);
		}
		// MO
		evnode = filex.element_by_name(x1, "mo");
		if (evnode == NULL)evnode = filex.element_by_name(x1, "MO");
		if (evnode != NULL){
			i = atoi(evnode->data.c_str());
			sendOutOfService[MSO] = i;
			mac.Format(L"Settings Change: Send out-of-service for MO set to %d.", i);
			m_BACdlg->m_status.AddString(mac);
		}
		// MV
		evnode = filex.element_by_name(x1, "mv");
		if (evnode == NULL)evnode = filex.element_by_name(x1, "MV");
		if (evnode != NULL){
			i = atoi(evnode->data.c_str());
			sendOutOfService[MSV] = i;
			mac.Format(L"Settings Change: Send out-of-service for MV set to %d.", i);
			m_BACdlg->m_status.AddString(mac);
		}
	}

	x1 = filex.element_by_name(BTMroot, "LogFile");
	if (evnode == NULL) evnode = filex.element_by_name(x1, "logFile");
	if (x1 != NULL){
		//strcpy(ch1, x1->data.c_str());
		//SetEventSavefile(ch1);
		SetEventSavefile(x1->data);
	}


	m_BACdlg->UpdateDevices();
	m_BACdlg->UpdateEvents();
	if (errorsFound == 0) {
		m_BACdlg->m_status.AddString(L"Event script file has been imported.");
	} else {
		m_BACdlg->m_status.AddString(L"NOTE- ERRORS WERE FOUND IN EVENT SCRIPT FILE!!!");
		m_BACdlg->m_status.AddString(L"Review the event script file and fix before reloading.");
	}
	m_BACdlg->m_status.AddString(L"Input summary:");
	mac.Format(L"Devices: %d", BACnetList.size());
	m_BACdlg->m_status.AddString(mac);
	mac.Format(L"Variables: %d", VARlist.size());
	m_BACdlg->m_status.AddString(mac);
	mac.Format(L"Events: %d", TRlist.size());
	m_BACdlg->m_status.AddString(mac);
	mac.Format(L"Errors: %d", errorsFound);
	m_BACdlg->m_status.AddString(mac);

	m_BACdlg->m_status.AddString(L"Import complete.");

	m_BACdlg->m_status.SetCurSel(m_BACdlg->m_status.GetCount() - 1);
#ifdef USEAFDD
	m_BACdlg->OnBnClickedResettimes();
	m_BACdlg->OnBnClickedStart();
#endif

	return 1;
}

// The event save file name is passed from the GUI.  This sub opens the CFile to be used.
int 
CBACnetTestModuleApp::SetEventSavefile(char *fileName)
{
	CString lcs;

	//evOut = fopen(fileName, "w");
	fopen_s(&evOut, fileName, "w");
	if (evOut == NULL){
		m_BACdlg->m_status.AddString(L"ERROR- could not open Events file.");
		return 0;
	}
	strcpy_s(evOutLabel,MAX_PATH, fileName);
	lcs.Format(L"Open Events file ");
	lcs += fileName;
	m_BACdlg->m_status.AddString(lcs);

	return 1;
}

int 
CBACnetTestModuleApp::SetEventSavefile(std::string fileName)
{
	char fc[MAX_PATH];

	std::copy(fileName.begin(), fileName.end(), fc);
	fc[fileName.size()] = 0;
	return(SetEventSavefile(fc));

}

void
CBACnetTestModuleApp::SetSendOutOfService(int object)
{
	if (object < 0) return;
	if (object >= 20) return;  // set to array length
	if (sendOutOfService[object] == 1){
		sendOutOfService[object] = 0;
		//m_BACdlg->m_status.AddString(L"Settings change: Not sending out-of-service commands with write commands");
	} else {
		sendOutOfService[object] = 1;
		//m_BACdlg->m_status.AddString(L"Settings change: Sending out-of-service commands with write commands");
	}

	return;
}

void 
CBACnetTestModuleApp::SetWritePriorityLevel(int i)
{
	if (i < 1) return;
	if (i > 16) return;

	writePriorityLevel = i;

	return;
}

int
CBACnetTestModuleApp::GetSendOutOfService(int objectid)	// calling this flips the value of sendOutOfService
{
	if (objectid < 0) return -1;
	if (objectid >= 20) return-1;  // set to array length

	return sendOutOfService[objectid];
}

void
CBACnetTestModuleApp::SetListRepeat(int i)
{
	if (i < 0) return;
	if (i > 1) return;

	TRlistRepeat = i;

	return;
}

int
CBACnetTestModuleApp::GetListRepeat()
{
	return TRlistRepeat;
}

void 
TimedRequest::SetFPV(int i) {
	if (i < -1) return; 
	if (i >= (int) theApp.VARlist.size()) return; 
	fpvar = i; 
}

void
TimedRequest::SetFPVModvar(int i) {
	if (i < -1) return;
	if (i >= (int)theApp.VARlist.size()) return;
	fpmodvar = i;
}

int 
FPvar::IsVar(char *inlab) { 
	if (inlab != NULL) {
		if (strcmp(inlab, label) == 0)
			return 1;
	}
	return 0;  
}

#ifdef USEAFDD
int 
CBACnetTestModuleApp::SendDataAFDD()
{
	double vals[20];
	int i;
	CTime ctnow = CTime::GetCurrentTime();
	time_t ttnow;
	
	ttnow = ctnow.GetTime();

	for (i = 0; i < TRlist.size(); i++)
	{
		vals[i] = TRlist[i].GetValue();
		if (TRlist[i].GetScaleAO() == 1) {
			vals[i] *= TRlist[i].GetScaleFactor();
		}
	}
	ctnow = TRlist[TRlist.size()-1].GetEventTime();
	//tBogus.tm_year = ctnow.GetYear();
	//tBogus.tm_mon = ctnow.GetMonth();
	//tBogus.tm_mday = ctnow.GetDay();
	//tBogus.tm_hour = ctnow.GetHour();
	//tBogus.tm_min = ctnow.GetMinute();
	//tBogus.tm_sec = ctnow.GetSecond();
	//
	//p_DllInput->SetCurrentTM(tBogus);
	//p_DllInput->SetCurrentSamples(vals, TRlist.size(), sizeof(double));
	i = 0;
	//AfxMessageBox(L"Calling AFDD");
	//i = AFDDdll::AFDD(ctnow.GetTime(), vals);
	//i = AFDDdll::AFDD(ttnow, vals);
	try {
		i = AFDD(ttnow, vals);
	}
	catch (...) {
		ttnow += 1;// breakpoint only
	}
	//AfxMessageBox(L"Return from AFDD");

	return i;
}



	void SetFPV(int i) { if (i < 0) return; if (i >= theApp.VARlist.size()) return; fpvar = i; }

#endif
BEGIN_MESSAGE_MAP(CBACnetTestModuleApp, CWinApp)
END_MESSAGE_MAP()
