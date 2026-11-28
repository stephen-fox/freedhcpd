# TODO

## Deployment

- Add OpenBSD-like rc.d script for single daemon deployents

## capsicum

- Investigate reducing /var/run/log capabilities, currently seems
  to allow everything
- Investigate moving `pftable_handler` sandboxing into separate function
  and reducing capabilities for stdio fds and syslog socket
- Fix sending of ICMP packets (may not be broken, may have been
  firewall policy stuff)
  - `icmp_echorequest 192.168.1.2: Not permitted in capability mode`
- Fix synchronization using multicast
