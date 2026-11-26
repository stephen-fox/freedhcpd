# Development

This document covers development topics for working on the project.

## Building

```sh
# Delete build artifacts:
(cd usr.sbin/dhcpd/ && make clean)

# Build only:
(cd usr.sbin/dhcpd/ && make)

# Install (must be run as root):
(cd usr.sbin/dhcpd/ && make install)
```

## Virtual test network automation

A virtual network can be created using the shell scripts in the `testing`
directory. These scripts must, unfortunately, be run as root.

Please find a summary of what these scripts do below:

- `destroy-net.sh` - Destroys all network interfaces created by the scripts
- `create-net.sh` - Creates the base network interface(s). This script's
  code is automatically executed by the other scripts
- `clientN.sh` (where "N" is a number) - Creates a DHCP client
- `server0.sh` - Creates a dhcpd server
- `peer-server.sh` - Creates a peer dhcpd server in a separate network
  namespace. Useful for simulating a lease synchronization peer running
  on a different computer

#### Simulating a server and some clients

Execute the following scripts in different shells:

- `client0.sh` (to create a DHCP client)
- `server0.sh` (to create a dhcpd instance)

w00t :)

## Syncing upstream

0. Install `git-filter-repo` package

1. Setup OpenBSD repository (can skip if a copy is present and its
   `master` branch is up to date):

```sh
cd ~/src

git clone https://github.com/openbsd/src openbsd-src
```

2. Extract dhcpd revision history:

```sh
cp -r openbsd-src openbsd-dhcpd

cd ~/src/openbsd-dhcpd

git filter-repo --path usr.sbin/dhcpd
```

3. Identify commits to sync and create git patches:

```sh
git format-patch START_HASH^..END_HASH -o patches
```

4. Ensure the patches apply to the upstream branch and apply them:

```sh
cd ~/src/freedhcpd

git checkout upstream

git checkout -b upstream-tmp

git am --3way ~/src/openbsd-dhcpd/patches/*

git checkout upstream

git merge --ff-only upstream-tmp

git branch -D upstream-tmp
```

5. Ensure the patches apply to the main branch, test the changes,
   and merge them:

```sh
git checkout main

git checkout main-tmp

git am --3way ~/src/openbsd-dhcpd/patches/*

# Test the build with the test scripts.

git checkout main

git merge --ff-only main-tmp

git branch -D main-tmp
```

#### Other ways to merge upstream branch into main

```sh
git cherry-pick <start-hash>^..<end-hash>

# Note, the above works - but you also need to find the commit hashes.
# I am not sure that is any better than just applying the patch files
# a second time.
```
