# freedhcpd

freedhcpd is a port of OpenBSD's IPv4 DHCP server, [dhcpd][openbsd-dhcpd],
to FreeBSD with [capsicum(4)][capsicum-manual] sandbox support.

The goal of freedhcpd is to provide a simple, security-conscious DHCP server
for FreeBSD with the smallest number of compatibility changes required to
make it work properly on FreeBSD.

[openbsd-dhcpd]: https://codeberg.org/OpenBSD/src/src/branch/master/usr.sbin/dhcpd
[capsicum-manual]: https://man.freebsd.org/cgi/man.cgi?query=capsicum

## Documentation

- [Security model](docs/security-model/README.md) - Overview of OpenBSD's
  dhcpd security model and freedhcpd's changes
- [Development](docs/development/README.md) - Developer resources. Includes
  instructions for building and testing freedhcpd and pulling upstream
  OpenBSD code
- [Deployment](docs/deployment/README.md) - How to deploy freedhcpd
- [History](docs/history/README.md) - Notes about preserving the revision
  history of ISC dhcpd and OpenBSD dhcpd

## Project status

While I have been working on freedhcpd for a while now and running it for
over two years on my home network, I am not doing anything super complicated
with it.

There are some minor issues like ICMP messages not being sent due to
capsicum restrictions. I am not thoroughly testing all of dhcpd's
features. In its current state, I would say only use this code if
you want to experiment.
