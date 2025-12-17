#include <stdio.h>
#include <stdlib.h>
#include <libvirt/libvirt.h>
#include <string.h>

int main(int argc, char *argv[])
{
	const char *uri = argv[2];
	char name[1024];
	strcpy(name,argv[1]);
	
	virConnectPtr conn;

	conn = virConnectOpen("qemu:///system");
	if (conn == NULL) {
		fprintf(stderr, "Failed to open connection to qemu:///system\n");
		return 1;
	}

	virDomainPtr dom;
        dom = virDomainLookupByName(conn,name);
	if (dom == NULL){
		fprintf(stderr,"Machine not found");
		return 1;
	}

	if (virDomainMigrateToURI(dom,uri,VIR_MIGRATE_UNSAFE,name,32) == -1){
		fprintf(stderr,"Failed to migrate\n");
		return 1;
	}

	virConnectClose(conn);
	return 0;
}
