#include "stdafx.h"
#include "BTMline.h"
#include "BACnet Test Module.h"


// id: line number on display
BTMline::BTMline(int id, int width)
{
	int colw = (int)( (width) / 21.0);
	int y;
	int base = 75;
	int lheight = 26;
	y = base + (id) * lheight;
	CRect cr = CRect(0,y,colw,y+lheight);
	CString cs1;
	//CRect cr = CRect(25,25, 50,50);
	int i;
	//char mac[20];
	//char router[20];
	//unsigned char routerip[20];
	//unsigned char devip[20];
	CString ds2;
	CWnd *mwin;	// pointer to main window
	CWinApp *mapp;// pointer to theApp

	mwin = AfxGetMainWnd();
	mapp = AfxGetApp();

	lineID = id;

	//FILE *op = fopen("BTM Status.txt", "a");
	//if (theApp.op != NULL){ fprintf(theApp.op, "Start BTMline\n"); fflush(theApp.op);}

	// Line
	line = new CEditDevice(id,1);
	line->Create(ES_NUMBER | ES_CENTER | WS_VISIBLE | WS_BORDER | ES_READONLY, cr, mwin, 1000 + (id * 100) + 1);
	line->EnableWindow(1);
	cs1.Format(L"%d", id);
	line->SetWindowText(cs1);
	line->SetReadOnly(1);

	// Date
	cr = CRect(colw, y, 3 * colw, y + lheight);
	date = new CMDateTimeCtrl(id);
	date->Create(WS_CHILD | WS_VISIBLE, cr, mwin, 1000 + (id * 100) + 2);
	//date->par = this;
	//date->on

	// Time
	cr = CRect(3*colw, y, 5 * colw, y + lheight);
	time = new CMDateTimeCtrl(id);
	time->Create(WS_CHILD | WS_VISIBLE | DTS_TIMEFORMAT, cr, mwin, 1000 + (id * 100) + 3);
	time->SetFormat(L"HH:mm");
	//time->par = this;

	// Mode
	cr = CRect(5 * colw, y, 7 * colw, y + lheight);
	mode = new CMComboBox(id,0);
	mode->Create(WS_CHILD | WS_VISIBLE | ES_CENTER | CBS_DROPDOWNLIST, cr, mwin, 1000 + (id * 100) + 4);
	mode->AddString(L"READ");
	mode->AddString(L"WRITE");
	mode->SetCurSel(0);

	//if (theApp.op != NULL){ fprintf(theApp.op, "BTMline start device\n"); fflush(theApp.op);}

	// Device
	cr = CRect(7 * colw, y, 11 * colw, y + lheight);
	device = new CMComboBox(id,1);
	device->Create(WS_CHILD | WS_VISIBLE | ES_CENTER | CBS_DROPDOWNLIST | CBS_HASSTRINGS | WS_VSCROLL, cr, mwin, 1000 + (id * 100) + 5);
	device->ModifyStyle(CBS_SORT, 0, 0);
	//device->ShowScrollBar(SB_VERT,1); //EnableScrollBar(SB_VERT, ESB_ENABLE_BOTH);
	device->EnableWindow(1);
	device->AddString(L"Select Device");
	//if (theApp.op != NULL){ fprintf(theApp.op, "BTMline start device loop:\n"); fflush(theApp.op);}

	/*  move this initialization out of BTMline 
	for (i = 0; i < mapp->.BACnetListCount; i++)
	{
		//if (theApp.op != NULL){ fprintf(theApp.op, "   BTMline start device loop %d / %d\n",i,theApp.BACnetListCount); fflush(theApp.op);}
		theApp.BACnetList[i].GetIP(&devip[0]);
		//if (theApp.op != NULL){ fprintf(theApp.op, "   BTMline start device loop GetRouterIP\n"); fflush(theApp.op);}
		theApp.BACnetList[i].GetRouterIP(&routerip[0]);
		//if (theApp.op != NULL){ fprintf(theApp.op, "   BTMline start device loop GetMAC\n"); fflush(theApp.op);}
		theApp.BACnetList[i].GetMAC(mac);
		//if (theApp.op != NULL){ fprintf(theApp.op, "   BTMline start device loop GetRouterMAC\n"); fflush(theApp.op);}
		theApp.BACnetList[i].GetRouterMAC(router);
		//if (theApp.op != NULL){ fprintf(theApp.op, "   BTMline start device loop step 2\n"); fflush(theApp.op);}
		if (theApp.op != NULL){ fprintf(theApp.op, "   BTMline device loop MAC:'%s'(%d) RTR:'%s'(%d) IP:'%03d.%03d.%03d.%03d' RTRIP:'%03d.%03d.%03d.%03d'\n", mac,strlen(mac), router, strlen(router), devip[0], devip[1], devip[2], devip[3], routerip[0], routerip[1], routerip[2], routerip[3]); fflush(theApp.op); }
		if (devip[0] > 0)  // if the device has an IP address, so does the router
		{
			if (router[0] > 0){
				ds2.Format(L"%03d.%03d.%03d.%03d / %03d.%03d.%03d.%03d", devip[0], devip[1], devip[2], devip[3], routerip[0], routerip[1], routerip[2], routerip[3]);
			}
			else {  // no router
				ds2.Format(L"%03d.%03d.%03d.%03d", devip[0], devip[1], devip[2], devip[3]);
			}
		}
		else if (routerip[0] > 0)  // router IP, device MAC
		{
			//ds2.Format(L"%s / %03d.%03d.%03d.%03d", mac, routerip[0], routerip[1], routerip[2], routerip[3]);
			ds2 = mac;
			ds2 += " / " + routerip[0], routerip[1], routerip[2], routerip[3];
		}
		else {	// device and router use MAC
			//ds2.Format(L"%s / %s", mac, router);
			ds2 = mac;
			if (strlen(router) > 0){
				ds2 += " / ";
				ds2 += router;
			} //else {
				//ds2 += " : NO RTR";
			//}
		}
		//if (theApp.op != NULL){ fprintf(theApp.op, "   BTMline start device loop step 3\n"); fflush(theApp.op);}
		device->AddString(ds2);

	}*/
	//device->AddString(L"NA");
	//device->AddString(L"HEY HEY HEY");
	//device->AddString(L"GOODBYE");
	i = device->GetItemHeight(0);
	device->GetClientRect(&cr);
	device->SetWindowPos(NULL, 0, 0, cr.right, i * 7, SWP_NOMOVE | SWP_NOZORDER);
	device->SetCurSel(0);
	device->SetDroppedWidth(6 * colw);

	//if (theApp.op != NULL){ fprintf(theApp.op, "BTMline start object\n"); fflush(theApp.op);}

	// BACnet Object
	cr = CRect(11 * colw, y, 13 * colw, y + lheight);
	object = new CMComboBox(id,2);
	object->Create(WS_CHILD | WS_VISIBLE | ES_CENTER | CBS_DROPDOWNLIST, cr, mwin, 1000 + (id * 100) + 6);
	i = object->GetItemHeight(-1);
	object->EnableWindow(1);
	object->AddString(L"AI");
	object->AddString(L"AO");
	object->AddString(L"AV");
	object->AddString(L"BI");
	object->AddString(L"BO");
	object->AddString(L"BV");
	object->AddString(L"MI");
	object->AddString(L"MO");
	object->AddString(L"MV");
	i = object->GetItemHeight(0);
	object->GetClientRect(&cr);
	object->SetWindowPos(NULL, 0, 0, cr.right, i*7, SWP_NOMOVE | SWP_NOZORDER);
	//object->AddString(L"NA");
	//object->AddString(L"HEY HEY HEY");
	//object->AddString(L"GOODBYE");
	//object->SetCurSel(0);
	object->SetDroppedWidth(6 * colw);
	//object->setdrop
	object->SetCurSel(0);

	//if (theApp.op != NULL){ fprintf(theApp.op, "BTMline start instance\n"); fflush(theApp.op);}

	// Instance
	cr = CRect(13 * colw, y, 15 * colw, y + lheight);
	instance = new CEditDevice(id,2);
	instance->Create(ES_NUMBER | ES_CENTER | WS_VISIBLE | WS_BORDER | WS_TABSTOP | WS_GROUP, cr, mwin, 1000 + (id * 100) + 7);
	instance->EnableWindow(1);
	//cs1.Format(L"%d", id);
	instance->SetWindowText(L"0");
	if (id > 0) instance->SetWindowPos(theApp.m_BACdlg->mybtm[id - 1].instance, cr.left, cr.top, cr.Width(), cr.Height(), SWP_NOMOVE);

	/*cr = CRect(15 * colw, y, 17 * colw, y + lheight);
	action = new CEditDevice(id);
	action->Create(ES_NUMBER | ES_CENTER | WS_VISIBLE | WS_BORDER, cr, mwin, 1000 + (id * 100) + 8);
	action->EnableWindow(1);
	cs1.Format(L"%d", id);
	action->SetWindowText(cs1);*/

	// Value
	cr = CRect(15 * colw, y, 17 * colw, y + lheight);
	value = new CEditDevice(id,3);
	value->Create(ES_CENTER | WS_VISIBLE | WS_BORDER | WS_TABSTOP | WS_GROUP, cr, mwin, 1000 + (id * 100) + 9);
	//if (id > 0) value->SetWindowPos(&CWnd::wndBottom, cr.left, cr.top, cr.Width(), cr.Height(), SWP_NOMOVE);
	if (id > 0) value->SetWindowPos(theApp.m_BACdlg->mybtm[id-1].value, cr.left, cr.top, cr.Width(), cr.Height(), SWP_NOMOVE);
	value->EnableWindow(0);	// default is read value
	value->SetWindowText(L"-999.00");

	// Comment
	cr = CRect(17 * colw, y, 21 * colw, y + lheight);
	comment = new CEditDevice(id,4);
	comment->Create(ES_LEFT | ES_CENTER | WS_VISIBLE | WS_BORDER | WS_TABSTOP | WS_GROUP | ES_AUTOHSCROLL, cr, mwin, 1000 + (id * 100) + 10);
	//comment->LimitText(1000);
	comment->EnableWindow(1);
	comment->SetWindowText(L"Enter comment");
	if (id > 0) comment->SetWindowPos(theApp.m_BACdlg->mybtm[id - 1].comment, cr.left, cr.top, cr.Width(), cr.Height(), SWP_NOMOVE);

	//if (theApp.op != NULL){
	//	fprintf(theApp.op, "BTMline exit\n");
		//fclose(op);
	//}
#ifdef USEAFDD
	SetStart();  // this is just to disable user input
#endif

}

BTMline::BTMline()
{
	lineID = 0;
}

BTMline::~BTMline()
{
}

/*int 
BTMline::SetValue(int id, CString text)
{
	switch (id)
	{
	case 1:// line

	default:
		break;
	}
}*/

// MAG note- lineID is the place in the array- this should not change
// displayID is the index to the TRlist item currently displayed
void
BTMline::SetDisplayID(int id){
	CString tx;

	tx.Format(L"%d", id);
	line->SetWindowText(tx);
	displayID = id;
}

int
BTMline::GetDisplayID(){
	return displayID;
}

void
BTMline::SetStart(){
	//line->EnableWindow(0);
	date->EnableWindow(0);
	time->EnableWindow(0);
	mode->EnableWindow(0);		// read or write
	device->EnableWindow(0);	// mac / router
	object->EnableWindow(0);	// BACnet object
	instance->EnableWindow(0);
	//action->EnableWindow(0);
	value->EnableWindow(0);
	//comment->EnableWindow(0);
}

void
BTMline::SetStop(){
#ifndef AFDD	// MAG controls are never enabled in AFDD version
	//line->EnableWindow(1);
	date->EnableWindow(1);
	time->EnableWindow(1);
	mode->EnableWindow(1);		// read or write
	device->EnableWindow(1);	// mac / router
	object->EnableWindow(1);	// BACnet object
	instance->EnableWindow(1);
	//action->EnableWindow(1);
	if(mode->GetCurSel() == 1) value->EnableWindow(1);
	//comment->EnableWindow(1);
#endif
}

CTime
BTMline::GetActivationTime(){
	//if (now == NULL) return(0);
	//now = startTime;

	return(startTime);
}

int
BTMline::AddDevice(CString ips){
	//if (ips == NULL) return(0);
	if (ips.GetLength() == 0) return(0);
	device->AddString(ips);

	return(1);
}

int 
BTMline::SetActivationTime(CTime ntime)
{
	startTime = ntime;
	date->SetTime(&ntime);
	time->SetTime(&ntime);
	return 1;
}

int 
BTMline::GetActivationTime(CTime *ntime)
{
	*ntime = startTime;

	return 1;
}


// Returns the current value.  Could be value entered for write, value read from device, or -999.0
double
BTMline::GetValue()
{
	CString cs1;

	value->GetWindowText(cs1);
	//if (cs1.Compare(L"?") == 0) return(-999.0);
	return _ttof(cs1);
}


// Sets the value of the request
int 
BTMline::SetValue(double nval)
{
	CString cs1;

	cs1.Format(L"%5.2f", nval);
	value->SetWindowText(cs1);
	return 1;
}


// Changes display states to match read/write state.  0 = read, 1 = write
int
BTMline::SetRW(int rw)
{
	if (rw == 0){// reading, disable value window
		value->EnableWindow(0);
		//value->SetWindowText(L"-999.00");
	} else {  // writing
		CString cs1;
		double v1;
		value->EnableWindow(1);
		v1 = theApp.TRlist[lineID + theApp.m_BACdlg->DisplayLineStart].GetValue();  // retrieve last value from TRlist for display
		cs1.Format(L"%5.2f", v1);
		value->SetWindowText(cs1);
	}
	return 0;
}

// Returns the current line ID
int
BTMline::GetLine()
{
	return lineID;
}

// Sets visibility of referenced line
int 
BTMline::SetVisible(int isvis)
{
	int st=0;
	line->ShowWindow(isvis);
	Sleep(st);
	date->ShowWindow(isvis);
	Sleep(st);
	time->ShowWindow(isvis);
	Sleep(st);
	mode->ShowWindow(isvis);		// read or write - read=0, write=1
	Sleep(st);
	device->ShowWindow(isvis);	// mac / router
	Sleep(st);
	object->ShowWindow(isvis);	// BACnet object
	Sleep(st);
	instance->ShowWindow(isvis);
	Sleep(st);
	value->ShowWindow(isvis);
	if (isvis){
		value->EnableWindow(theApp.TRlist[lineID + theApp.m_BACdlg->DisplayLineStart].GetRW());
	}
	Sleep(st);
	comment->ShowWindow(isvis);

	return 0;
}

// updates the display showing nline
int
BTMline::DisplayLine(int nline)
{
	TimedRequest *ntr;
	CString cs1;

	if (nline >= theApp.TRlist.size()){
		return 0;
	}

	SetVisible(1);
	
	ntr = &theApp.TRlist[nline];

	if (ntr == NULL){
		return 0;
	}

	SetDisplayID(nline);
	SetActivationTime(ntr->GetEventTime());
	mode->SetCurSel(ntr->GetRW());
	device->SetCurSel(ntr->GetDevice()+1);
	object->SetObjectSel(ntr->GetBACnetObject());
	//object->SetCurSel(ntr->GetBACnetObject());
	cs1.Format(L"%d", ntr->GetInstance());
	instance->SetWindowText(cs1);
	cs1.Format(L"%5.2f", ntr->GetValue());
	value->SetWindowText(cs1);
	comment->SetWindowText(ntr->GetComment());
		
	/* for reference
	CEditDevice		*line;
	CMDateTimeCtrl	*date;
	CMDateTimeCtrl	*time;
	CMComboBox		*mode;		// read or write - read=0, write=1
	CMComboBox		*device;	// mac / router
	CMComboBox		*object;	// BACnet object
	CEditDevice		*instance;
	//CEditDevice		*action;
	CEditDevice		*value;
	CEditDevice		*comment;
*/
	return 0;
}

int 
BTMline::GetDeviceCount()
{
	return device->GetCount() - 1;  // -1 is because of the 'select device' line
}