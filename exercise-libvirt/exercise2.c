#include <stdio.h>
#include <stdlib.h>
#include <libvirt/libvirt.h>


int main(int argc, char *argv[])
{
	virConnectPtr conn;

	conn = virConnectOpen("qemu+ssh://172.19.3.37/system");
	if (conn == NULL) {
		fprintf(stderr, "Failed to open connection to qemu:///system\n");
		return 1;
	}
	fprintf(stdout,"Connected \n");

	char* host = virConnectGetHostname(conn);
	fprintf(stdout, "Hostname:%s\n", host);
	free(host);

	virNodeInfo nodeinfo;
	virNodeGetInfo(conn,&nodeinfo);
	fprintf(stdout, "Number of CPUs: %u\n", nodeinfo.cpus);
	fprintf(stdout, "MHz of CPUs: %u\n", nodeinfo.mhz);
	fprintf(stdout, "Number of NUMA nodes: %u\n", nodeinfo.nodes);
	fprintf(stdout, "Number of CPU sockets: %u\n", nodeinfo.sockets);
	fprintf(stdout, "Number of CPU cores per socket: %u\n", nodeinfo.cores);
	fprintf(stdout, "Number of CPU threads per core: %u\n", nodeinfo.threads);

	unsigned long long node_free_memory;
	node_free_memory = virNodeGetFreeMemory(conn);
	fprintf(stdout, "Node free memory: %llu Kb\n", node_free_memory/1024);
	
	virConnectClose(conn);
	return 0;
}
