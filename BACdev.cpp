#include "BACdev.h"
#include "stdafx.h"
#include "BACnet Test Module.h"

int BACdev::maxIndex = 0;

BACdev::BACdev()
{
	mac[0] = 0;
	routermac[0] = 0;
	routerip[0] = 0;
	ip[0] = 0;
	ipport = 0;
	net = 0;
	routeripport = 0;
	index = maxIndex;
	label[0] = 0;
	maxIndex++;
}

BACdev::BACdev(int ind1)
{
	index = ind1;
	if (ind1 > maxIndex) maxIndex = ind1;
	mac[0] = 0;
	routermac[0] = 0;
	routerip[0] = 0;
	ip[0] = 0;
	ipport = 0;
	net = 0;
	label[0] = 0;
	routeripport = 0;
}

BACdev::~BACdev()
{
}

// used to save human readable version of MAC
int BACdev::SetMAC(char *nmac){
	if (strlen(nmac) < 0)
	{
		return(0);
	}
	char *cp = nmac;
	if (strncmp(nmac, "0x", 2) == 0) cp += 2;
	strncpy_s(mac, cp, 12);
	//mac[12] = 0;
	return(1);
}

// used to save human readable version of MAC
int BACdev::SetMAC(unsigned char *nmac){
	sprintf_s(mac, "%X%X%X%X%X%X", nmac[0], nmac[1], nmac[2], nmac[3], nmac[4], nmac[5]);
	return(1);
}

int BACdev::GetMAC(char *nmac){
	strncpy_s(nmac, 14, mac, 12);
	nmac[12] = 0;
	return(1);
}

int BACdev::SetIP(unsigned char nip[4]){
	memcpy(ip, nip, 4);
	return(1);
}

int BACdev::SetIP(char *nip){
	char *cp;
	if (strcmp(nip, "0.0.0.0") == 0){
		memset(ip, 0, 4 * sizeof(char));
		return 0;
	}
	cp = nip;
	ip[0] = atoi(cp);
	if (ip[0] == 0) return(1);  // if sent "" it will be caught here

	for (int i = 1; i < 4; i++)
	{
		cp = strchr(cp, '.');
		if (cp == NULL){
			ip[0] = 0;
			return(0);
		}
		cp++;
		ip[i] = atoi(cp);
	}
	return(1);
}

int BACdev::GetIP(unsigned char nip[4]){
	memcpy(nip, ip, 4);
	return(1);
}

int BACdev::GetIPPort(){
	return(ipport); // usually 0xBAC0 (47808) or 0xBAC1 (47809)
}

int BACdev::SetIPPort(char *nipp){
	int i;
	if (nipp == NULL) return(0);
	if (strncmp(nipp, "0x", 2) == 0){
		i = strtol(nipp, NULL, 16);
	}
	else {
		i = atoi(nipp);
	}
	return(SetIPPort(i));
}

int BACdev::SetIPPort(int nipp){
	if (nipp < 0){
		ipport = 0xBAC0;
		return(0);
	}
	if (nipp > 0xFFFF) {
		ipport = 0xBAC0;
		return(0);
	}

	ipport = nipp;
	//if (ipport == 0) ipport = 0xBAC0;
	return(1);
}

int BACdev::GetNet(){
	return(net);
}

int BACdev::SetNet(char *nipp){
	int i;
	if (nipp == NULL) return(0);
	i = atoi(nipp);
	return(SetNet(i));
}


int BACdev::SetNet(int nnet){
	if (nnet < 0) return(0);		// range os 1-0xFFFF, but allowing 0 for cases when net is not known
	if (nnet >= 0xFFFF) return(0);  // 0xFFFF is broadcast
	net = nnet;
	return(1);
}

int BACdev::SetRouterMAC(char *nmac){
	if (strlen(nmac) == 0)
	{
		return(0);
	}
	strncpy_s(routermac, nmac, 12);
	routermac[12] = 0;
	return(1);
}

// used to save human readable version of MAC
int BACdev::SetRouterMAC(unsigned char *nmac){
	sprintf_s(routermac, "%X%X%X%X%X%X", nmac[0], nmac[1], nmac[2], nmac[3], nmac[4], nmac[5]);
	return(1);
}

int BACdev::GetRouterMAC(char *nmac){
	strncpy_s(nmac, 14, routermac, 12);
	nmac[12] = 0;
	return(1);
}
int BACdev::SetRouterIP(unsigned char nip[4]){
	memcpy(routerip, nip, 4);
	return(1);
}

int BACdev::SetRouterIP(char *nip){
	char *cp;
	cp = nip;
	if (strcmp(nip, "0.0.0.0") == 0){
		memset(routerip, 0, 4 * sizeof(char));
		return 0;
	}
	routerip[0] = atoi(cp);
	if (routerip[0] == 0) return(1);
	for (int i = 1; i < 4; i++)
	{
		cp = strchr(cp, '.');
		if (cp == NULL){
			routerip[0] = 0;
			return(0);
		}
		cp++;
		routerip[i] = atoi(cp);
	}
	return(1);
}

int BACdev::GetRouterIP(unsigned char nip[4]){
	memcpy(nip, routerip, 4);
	return(1);
}
int BACdev::GetRouterPort(){
	return(routeripport);
}

int BACdev::SetRouterPort(char *nipp){
	int i;
	if (nipp == NULL) return(0);
	if (strncmp(nipp, "0x", 2) == 0){
		i = strtol(nipp, NULL, 16);
	} else {
		i = atoi(nipp);
	}
	return(SetRouterPort(i));
}


int BACdev::SetRouterPort(int nipp){
	if (nipp < 0){
		routeripport = 0xBAC0;
		return(0);
	}
	if (nipp > 0xFFFF) {
		routeripport = 0xBAC0;
		return(0);
	}

	routeripport = nipp;
	//if (routeripport == 0) routeripport = 0xBAC0;
	return(1);
}

// returns: 0 if there is any difference between in2 and this
//			1 if in2 is the same as this
int BACdev::Compare(BACdev *in2){
	if (ipport != in2->ipport) return 0;
	if (net != in2->net) return 0;
	if (routeripport != in2->routeripport) return 0;
	if (configID != in2->configID) return 0;

	if (strcmp(mac, in2->mac) != 0) return 0;
	if (strcmp(ip, in2->ip) != 0) return 0;
	if (strcmp(routermac, in2->routermac) != 0) return 0;
	if (strcmp(routerip, in2->routerip) != 0) return 0;

	return 1;
}

void 
BACdev::SetIndex(int ind1)
{
	index = ind1;
}

int 
BACdev::GetIndex()
{
	return(index);
}

int 
BACdev::GetDeviceLabel(char *newlabel)
{
	if (newlabel == NULL) return 0;
	strcpy_s(newlabel, 100, label);
	
	return 1;
}

int
BACdev::SetDeviceLabel(char *newlabel)
{
	if (newlabel == NULL) return 0;
	strcpy_s(label, 100, newlabel);

	return 1;
}