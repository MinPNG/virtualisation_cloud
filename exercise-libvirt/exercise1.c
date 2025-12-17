#include <stdio.h>
#include <stdlib.h>
#include <libvirt/libvirt.h>
#include <string.h>

int main(int argc, char *argv[])
{
	const char *uri = argv[1];
	virConnectPtr conn;
	conn = virConnectOpen(uri);
	if (conn == NULL) {
		fprintf(stderr, "Failed to open connection to qemu:///system\n");
		return 1;
	}
	char* host = virConnectGetHostname(conn);
	fprintf(stdout, "Connected to :%s\n", host);
	free(host);

		
	virConnectClose(conn);
	return 0;
}
