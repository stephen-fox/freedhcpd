# TODO

## Deployment

- Add OpenBSD-like rc.d script for single daemon deployents

## capsicum

- Investigate reducing /dev/null capabilities, currently seems to
  allow everything
- Investigate reducing /var/run/log capabilities, currently seems
  to allow everything
- Fix sending of ICMP packets (may not be broken, may have been
  firewall policy stuff)
  - `icmp_echorequest 192.168.1.2: Not permitted in capability mode`
- Fix synchronization using multicast
