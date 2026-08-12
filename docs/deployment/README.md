# Deployment

This document discusses different strategies for deploying freedhcpd.

## Single daemon rc.d script

This is what OpenBSD's dhcpd rc.d script does.

## Multi-daemon rc.d script (`dhcpdnet`)

freedhcpd includes a rc.d script named [`dhcpdnet`][dhcpdnet-script] that
allows freedhcpd to be deployed on a per-network-interface basis.

[dhcpdnet-script]: ../../deployment/dhcpdnet

While all networks are untrustworthy, some networks (like guest and
IoT networks) are *even more* untrustworthy. dhcpd is often deployed
as a single process that handles DHCP request for different networks.
As an additional layer of isolation, I wanted each network's DHCP to
be handled by a dedicated dhcpd process. FreeBSD's capsicum(4)
provides a strong process isolation mechanism, even allowing
processes running as the same user to be isolated from each
other. 

dhcpdnet allows dhcpd to be deployed on a per-network-interface basis.
Please refer to the rc.d script's comments for setup and usage
instructions.
