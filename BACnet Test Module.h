
// BACnet Test Module.h : main header file for the PROJECT_NAME application
//
// MAG July 2016 NOTE- Officially change name of project from BACnet Test Module (BTM) to Functional Performance Test Module (FPTM)
// Many labels and text items were changed prior to this.
// MAG 190808 Add capability to use variable for second value when modifying a write value. Add TimedReqest::fpmodvar and associated
//     set/get functions. Modified script read/write subroutines. Modified TimedRequest::ProcessVar().
#pragma once

//#ifdef USEAFDD
//typedef int(__stdcall *f_AFDD)(time_t t, float *input);
//typedef int(__stdcall *f_InitAFDD)();	// also works for StartTimer
//typedef int(__stdcall *f_AFDDGetStates)(int *v);
//#endif

#ifndef __AFXWIN_H__
	#error "include 'stdafx.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols
#ifdef USEAFDD
#include <future>
#include "dllExports.h"
typedef std::vector< std::string > Alerts_t;
#endif
#include <string.h>
#include <locale.h>     /* struct lconv, setlocale, localeconv */
#include <vector>
#include "BACnet Test ModuleDlg.h"
#include <tchar.h>
#include <iostream>
#include <sstream>
#include <iomanip>
#include "mxml.h"
#include "BACdev.h"
//#include <ctime>
#ifdef USEAFDD
//typedef int(__cdecl *f_IntTimeDouble)(time_t dataTime, double *input);
typedef int(*f_IntTimeDouble)(time_t dataTime, double *input);
//typedef int(__stdcall *f_IntVoid)();
//typedef int(__stdcall *f_IntInt)(int input);
typedef int( *f_IntVoid)();
typedef int( *f_IntInt)(int input);

#endif



// MAG 180904 note- used in other projects via exports, do not change unless other projects are modified too!
// used in: -BACdll and all updated projects using it
typedef struct tagdevAddr { // Holds all network address info for a source, dest, or router
	unsigned char	mac_device[6];		// mac of device (raw, not printable chars)
	int				mac_device_len;		// length of mac_device, in octets
	int				mac_device_dec;		// mac of device in decimal (if possible, or 0)
	char			mac_device_pr[15];	// mac of device (in printable chars, might include 0x and \n)
	unsigned char	ip[4];				// ip address of this device
	int				ip_port;			// should be 0xBAC0 (47808) by default
	char			ip_or_eth;			// ip = 1, eth = 0, both = 3
	int				net;				// network device is on
} DevAddr;

#define WRITE_LEVEL 8 // initial priority level for writing BACnet values

// functional performance scripting variables
// pretty basic to start, add more functionality as needed.
// NOTE- when a TR with a non-null FPvar is read, the value read is written to the FPvar
class FPvar {
private:
	double	value;	// if using a stored value
	char	label[50];
public:
	FPvar(char *l1){ value = 0; strcpy(label, l1); }
	FPvar(char *l1, double v1){ value = v1; strcpy(label, l1); }
	double GetValue(){ return value; };
	void SetValue(double v1){ value = v1; }
	void SetValue(char *v1) { if (v1 == NULL) return; value = atof(v1); }
	void GetLabel(char *opl){ if (opl != NULL) strcpy(opl, label); }
	void SetLabel(char *opl) { if (opl != NULL) strcpy(label, opl); }
	int IsVar(char *inlab);// { { if (inlab != NULL) if (strcmp(inlab, label) == 1) return 1; return 0;  } }
};

// each instance of this class represents one read/write request as displayed on the GUI
class TimedRequest {
public:
	TimedRequest();
	TimedRequest(int dev, CTime	evTime, int obj, int inst, int rw, double val);
	TimedRequest(int dev, CTime	evTime, int obj, int inst, int rw, double val, FPvar *fp);
	~TimedRequest();
private:
	int		bacdevice;  // position in BACnetList
	CTime	eventTime;	// time/date to set it off
	int		object;		// BACnet object
	int		instance;	// instance of BACnet object
	int		readwrite;	// read=0, write=1, reset=2 MAG 200512 add reset
	double	value;		// value to be written, or last value read
	CString	comment;	// text comment, may be changed by user
	CString cs1;
	//FPvar	*fpvar;		// variable optionally used to modify write value, or to hold a value read in
	int		fpvar;		// index to VARlist, -1 for not used
	int		fprelate;	// variable relation to value: 1:add 2:subtract 3:multiply 4:divide by 5:set to 
	double	fpvalue;	// <modvalue> used with operator NOTE NOT VALUE READ/WRITE from/to controller- this modifies write values with fprelate
	int		fpmodvar;	// <modvar> used instead of fpvalue as second term in operation- used only with fprelate
	int		initOutOfService;	// MAG 170327 add to check if point is already out of service when testing starts.  scan when run button is pressed
	int		initPriorityLevel;	// MAG 170410 initial priority level (above default), or -1.  Should match write priority level.  Really acts like a bool to check if initValue is used.
	double	initValue;	// MAG 170410 initial value at priority level (above default)
	int		stale;		// MAG 170421 number of cycles value not read, timeout on request
	int		scaleAO;	// MAG 170502 if AO is read at range 0-100, need to scale to 0-1.  Scale if set to 1
	double	scaleFactor;// MAG 170519 scaling factor, set to 0.01 to scale 0-100 to 0-1.

public:
	void ResetLine();	// MAG 170502 use to reset line to init values, i.e. when changing parameters
	CTime GetEventTime();
	int SetEventTime(CTime newtime);
	int SetEventTime(struct tm *newtime);
	// Sets the value of bacdevice
	int SetDevice(int id);
	// Returns the value of bacdevice
	int GetDevice();
	// sets the value of object
	int SetBACnetObject(int nobj);
	// sets the value of object by drop-down index
	int SetBACnetObjectIndex(int index);
	// returns the value of the object
	int GetBACnetObject();
	// sets the value of the object instance
	int SetInstance(int ninst);
	// returns the value of the oject instance
	int GetInstance();
	// sets the value of the read/write property
	int SetRW(int nrw);
	// returns the value of the read/write property
	int GetRW();
	// sets the value of the value variable (really?)
	int SetValue(double nval);
	// if you have to ask...
	double GetValue();
	int SetComment(CString ncomment);
	CString GetComment();
	double ProcessVar();
	int GetInitOOS();
	void SetInitOOS(int i);
	void SetInitValues(int i, double val);
	void GetInitValues(int *i, double *val);
	void IncStale();
	int GetStale();
	void ResetStale();
	int GetScaleAO();
	void SetScaleAO(int i=0);// for when a line is changed, i.e. to a new AO point or on a diff controller.
	int SetScaleFactor(double nv);		// MAG 170519 add scale factor
	double GetScaleFactor();		// MAG 170519 add scale factor

	void SetFPV(int i);// { if (i < 0) return; if (i >= theApp.VARlist.size()) return; fpvar = i; }
	void SetFPVOperator(int i) { fprelate = i; };
	void SetFPVValue(double i) { fpvalue = i; };
	void SetFPVModvar(int i);

	int GetFPV() { return fpvar; }
	int GetFPVRelate() { return fprelate; }
	double GetFPVValue() { return fpvalue; }
	int GetFPVModvar() { return fpmodvar; }	// returns index into var array
};


// copied from BACnet DLL
#define IPHMAX 50	// size of IPH array
typedef struct tagIPhelper {
	char			**mac;
	char			**router;
	char			**bv;
	unsigned char	**ip;
	unsigned char	**routerip;
	int				*ipport;
	int				*routerport;
	int				*net;
	int				*obj;
	int				*inst;
	int				*prop;
	int				*prty;
	int				*index;
} IPhelper;


// CBACnetTestModuleApp:
// See BACnet Test Module.cpp for the implementation of this class
//
#define AI 0
#define AO 1
#define AV 2
#define BI 3
#define BO 4
#define BV 5
#define MSI 13
#define MSO 14
#define MSV 19

class CBACnetTestModuleApp : public CWinApp
{
public:
	CBACnetTestModuleApp(void);
	~CBACnetTestModuleApp(void);

	std::vector<BACdev>			BACnetList;
	int							BACnetReadCount;	// count of devices read from DLL, to differentiate from ones read from settings file
	//int							BACnetCount1;		// count of ethernet dev only
	std::vector<TimedRequest>	TRlist;				// list of timed requests- should mirror content of dialog->mybtm
	int							TRlistRepeat;		// if == 0, no repeat, if > 0 repeat at (value) minutes
	std::vector<FPvar>			VARlist;			// list of variables used with timed requests
	int							AddTask();			// adds an item to TRlist
	int							DeleteTask(int id);	// deletes an item from TRlist
	IPhelper					iph;
	int							*fault;			// used in RunRequest and RunReset

	void						InitIPH();  // init iph structure
	// functions for setting the send-out-of-service request
	int							GetSendOutOfService(int objectid);
	void						SetSendOutOfService(int objectid);	// calling this flips the value of sendOutOfService
	void						SetListRepeat(int i);
	int							GetListRepeat();

	//enum ObjectTypes
	//{
	//	AI, AO, AV, BI, BO, BV, MSI, MSO, MSV
	//};

	int	AddBACnetDevices();
	int	UpdateBACnetDevices();
	//FILE *op;
	FILE *evOut;		// output from events
	char evOutLabel[MAX_PATH];	// store the label if needed to save config
	//FILE *opf;			// output file for debugging
	int	LaunchState;	// 0 == stopped 1 == started
	// MAG note- the timer is in the dialog
	// based on example at https://msdn.microsoft.com/en-us/library/49313fdf.aspx
	/*void CALLBACK MyTimerProc(
		HWND hWnd,      // handle of CWnd that called SetTimer
		UINT nMsg,      // WM_TIMER
		UINT_PTR nIDEvent,   // timer identification
		DWORD dwTime    // system time
		);*/
// Overrides
public:
	virtual BOOL InitInstance();
	CBACnetTestModuleDlg *m_BACdlg;

// Implementation

	//DECLARE_MESSAGE_MAP()
	int RunRequest(int rid);
	int RunReset(int rid);
	int SaveToFile(char  *opname);
	int ReadFromFile(char *ipname);
	int ResetDelay(int interval);
private:
	mxml filex;
	int		sendOutOfService[20];	// MAG NOTE- use native object type value, i.e. AI = 0, MSV = 19;
	//int		initOutOfService[20];	// MAG 170327 was this out of service prior to testing?  
	int		writePriorityLevel;
public:
	// The event save file name is passed from the GUI.  This sub opens the CFile to be used.
	int SetEventSavefile(char *fileName);
	int SetEventSavefile(std::string fileName);

	// functions for the priority level when writing
	int GetWritePriorityLevel() { return writePriorityLevel; };
	void  SetWritePriorityLevel(int lvl);

#ifdef USEAFDD
	// Added March 2016
	//EInput* p_DllInput = EPortHandles::GetPortIn();
	//EOutput* p_DllOutput = EPortHandles::GetPortOut();
	//Alerts_t *Alerts;// (0);
	//std::tm tBogus = { 0 };
	//std::string strmBuffer = " ";

	int SendDataAFDD();

	HINSTANCE hLinkDLL;
	f_IntTimeDouble AFDD;
	f_IntVoid InitAFDD;
	f_IntInt AFDDGetStates;
	f_IntVoid StartTimer;
	f_IntVoid OpenAFDDWindow;

	//f_AFDD AFDD;
	//f_InitAFDD InitAFDD;
	//f_AFDDGetStates AFDDGetStates;
	//f_InitAFDD StartTimer;
#endif
	DECLARE_MESSAGE_MAP()
};

extern CBACnetTestModuleApp theApp;