#include <sys/capsicum.h>

#include "dhcpd_compat.h"
#include "log.h"

/*
 * sandbox_dhcpd uses cap_enter(2) to sandbox the process and limits
 * the rights of existing process descriptors.
 *
 * The process is exited if any of the sandboxing code fails,
 */
void
sandbox_dhcpd(void)
{
	cap_rights_t empty_rights;
	cap_rights_t stderr_rights;

	cap_rights_init(&empty_rights);
	cap_rights_init(&stderr_rights, CAP_WRITE);

	if (cap_rights_limit(0, &empty_rights) < 0)
		fatal("cap_rights_limit on stdin failed");
	if (cap_rights_limit(1, &empty_rights) < 0)
		fatal("cap_rights_limit on stdout failed");
	if (cap_rights_limit(2, &stderr_rights) < 0)
		fatal("cap_rights_limit on stderr failed");

	if (cap_enter())
		fatal("cap_enter failed");
}
