#include <stdio.h>
#include <stdlib.h>
#include <libvirt/libvirt.h>

int main (int argc, char *argv[])
{
	virConnectPtr conn;

	conn = virConnectOpen("qemu:///system");
	if (conn == NULL) {
		fprintf(stderr, "Failed to open connection to qemu:///system\n");
		return 1;
	}
	
	int i;
	int numDomains, numActive;
	int *activeDomains;
	
   	numDomains = virConnectNumOfDomains(conn);
    	activeDomains = malloc(sizeof(int) * numDomains);
    	numActive = virConnectListDomains(conn, activeDomains, numDomains);

    	printf("Active domain IDs:\n");
    	for (i = 0; i < numActive; i++) {
        	virDomainPtr dom = virDomainLookupByID(conn, activeDomains[i]);
        	if (dom != NULL) {
            		virDomainInfo info;
            		if (virDomainGetInfo(dom, &info) == 0) {
                		const char *name = virDomainGetName(dom);
                		unsigned long long cpuTime = info.cpuTime;

                		printf("id : %d, nom : %s\n", activeDomains[i], name);
                		printf("state : %d\n", info.state);
                		printf("maxMem : %lu\n", info.maxMem);
                		printf("memory : %lu\n", info.memory);
               			printf("nrVirtCpu : %d\n", info.nrVirtCpu);
                		printf("cpuTime : %llu\n", cpuTime);
            		}
            	virDomainFree(dom);
        	}
    	}
    	free(activeDomains);

	int numDomainInactive, numInactive;
	char **inactiveDomains;
    	numDomainInactive = virConnectNumOfDefinedDomains(conn);
    	inactiveDomains = malloc(sizeof(char*) * numDomainInactive);
    	numInactive = virConnectListDefinedDomains(conn, inactiveDomains, numDomainInactive);

    	printf("Inactive domain names:\n");
    	for (i = 0; i < numInactive; i++) {
		printf("name : %s\n", inactiveDomains[i]);
		free(inactiveDomains[i]);
    	}

	virConnectClose(conn);
	return 0;
}
