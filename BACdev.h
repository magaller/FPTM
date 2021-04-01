#pragma once
#include "resource.h"		// main symbols
#include <string.h>
//#include "BACnet Test ModuleDlg.h"
//

class BACdev
{
public:
	BACdev();
	BACdev(int index);	// constructor which sets the index
	~BACdev();

	int SetMAC(char *mac);			// used for 12-byte human readable version
	int SetMAC(unsigned char *mac);	// used for 6-byte digital version
	int GetMAC(char *mac);
	int SetIP(unsigned char ip[4]);
	int SetIP(char *ip);
	int GetIP(unsigned char ip[4]);
	int GetIPPort();
	int SetIPPort(int ipp);
	int SetIPPort(char *ipp);
	int GetNet();
	int SetNet(int net);
	int SetNet(char *net);
	int SetRouterMAC(char mac[20]);
	int SetRouterMAC(unsigned char *mac);	// used for 6-byte digital version
	int GetRouterMAC(char mac[20]);
	int SetRouterIP(unsigned char ip[4]);
	int SetRouterIP(char *ip);
	int GetRouterIP(unsigned char ip[4]);
	int GetRouterPort();
	int SetRouterPort(int ipp);
	int SetRouterPort(char *ipp);
	int SetDeviceLabel(char *newlabel);
	int GetDeviceLabel(char *newlabel);
	// convert string-based IP to binary IP
	int IP_from_string(char *cpin, unsigned char *ip);
	int Compare(BACdev *in2);				// compare this with another BACdev
	int GetIndex(void);	// returns the index
	//*BACdev GetDevice(int index);	// return pointer to BACdev indicated by index, or NULL
	void SetIndex(int ind1);	// sets the index
private:
	// Note that all addresses are stored as text versions, not binary versions
	char			mac[20];		// printable, human readable version of MAC
	char			ip[20];			// ex. "129.6.162.135"
	int				ipport;
	int				net;
	char			routermac[20];
	char			routerip[20];
	int				routeripport;

	int				configID;	//0:IP/rIP, 1: MAC/rIP, 2: MAC/rMAC, 3: IP only, 4: MAC only
	int				index;		// MAG identifier, used when reading or writing file to associate with event.  
	static int		maxIndex;	// highest assigned index
	char			label[100];	// text label for display
public:
	// Sets the configID variable
	int SetConfigID(int nid);
	// Returns the value of ConfigID
	int GetConfigID();
	// Auto determines the proper configID
	int AutoConfigID();
};