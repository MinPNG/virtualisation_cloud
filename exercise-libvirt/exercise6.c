#include <stdio.h>
#include <stdlib.h>
#include <libvirt/libvirt.h>
#define SAVE "/var/lib/libvirt/qemu/save/guest.save"

int main(int argc, char *argv[])
{
	virConnectPtr conn;

	conn = virConnectOpen("qemu:///system");
	if (conn == NULL) {
		fprintf(stderr, "Failed to open connection to qemu:///system\n");
		return 1;
	}

	system("./exercise3");

	const char* name;
	int numActive;
	int *activeDomains;
	
   	if ( (numActive = virConnectNumOfDomains(conn)) == 0){
		printf("No domain active to suspend\n");
		return 1;
	}
    	activeDomains = malloc(sizeof(int) * numActive);
    	numActive = virConnectListDomains(conn, activeDomains, numActive);

        virDomainPtr dom = virDomainLookupByID(conn,activeDomains[0]);
        if (dom != NULL) {
            	virDomainInfo info;
            	if (virDomainGetInfo(dom, &info) == 0) {
                	name = virDomainGetName(dom);
			printf("Suspending  %s.......\n",name);
			if (virDomainSave(dom,SAVE) == -1){
				fprintf(stderr, "Failed to suspend %s\n",name);
				return 1;
			}
            	}
	virDomainFree(dom);
        }
    	free(activeDomains);

	system("./exercise3");

	int numInactive;
	char **inactiveDomains;
    	if ( (numInactive = virConnectNumOfDefinedDomains(conn)) == 0){
		printf("No domain inactive to restore\n");
		return 1;
	}
    	inactiveDomains = malloc(sizeof(char*) * numInactive);
    	numInactive = virConnectListDefinedDomains(conn, inactiveDomains, numInactive);

    	dom = virDomainLookupByName(conn, name);
        	if (dom != NULL) {
			printf("Restoring %s.......\n",name);
			if (virDomainRestore(conn,SAVE) == -1){
				fprintf(stderr, "Failed to restore %s\n",name);
				return 1;
			}
		}	
		virDomainFree(dom);
	
	system("./exercise3");
	
	virConnectClose(conn);
	return 0;
}
