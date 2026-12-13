# Chapter 5: Security Mechanisms

> Slides 143-162

## Overview

Security mechanisms are the tools and techniques used to implement security services. A mechanism may work alone or together with others. This chapter covers four of them:

- Firewall
- Proxy server
- Intrusion Detection System (IDS) / Intrusion Prevention System (IPS)
- Virtual Private Network (VPN)

## 1. Firewall

A firewall is a network security device (hardware, software, or both) that monitors incoming and outgoing traffic and **allows or blocks** it based on defined security rules. It forms a barrier between a trusted internal network and untrusted outside networks such as the Internet.

### Types of firewalls

| Type | How it works | Notes |
|------|--------------|-------|
| **Proxy firewall** | Acts as a gateway between networks for a specific application | One of the earliest types. Can cache content and prevent direct connections, but may limit throughput and supported applications |
| **Stateful inspection firewall** | Allows or blocks traffic based on state, port, and protocol, tracking each connection from open to close | The "traditional" firewall. Decisions use admin rules plus context from earlier packets |
| **UTM (unified threat management) firewall** | Combines stateful inspection with intrusion prevention and antivirus, often with cloud management | Focus on simplicity and ease of use |
| **NGFW (next-generation firewall)** | Goes beyond packet filtering and stateful inspection to block advanced malware and application-layer attacks | See requirements below |

### What a next-generation firewall must include (per Gartner)

- Standard firewall capabilities such as stateful inspection
- Integrated intrusion prevention
- Application awareness and control to see and block risky apps
- Upgrade paths for future information feeds
- Techniques to address evolving security threats

## 2. Proxy Server

A proxy server is an intermediary that sits between end-user clients and the destinations they browse, translating traffic between networks or protocols.

### How it works

The proxy has its own IP address. Your request goes to the proxy, the proxy gets the response from the web server, and then forwards the page to your browser.

### Benefits

1. **Enhanced security:** can act like a firewall and hides your IP address from attackers.
2. **Privacy:** helps avoid unwanted ads and IP-specific tracking.
3. Other uses depend on policy, such as content caching and controlling access.

### Types

| Type | Description |
|------|-------------|
| **Forward proxy** | The client's request goes through the internal network's proxy to the internet |
| **Open proxy** | Lets clients conceal their IP address while browsing |
| **Reverse proxy** | Requests are forwarded to one or more servers, and the response appears as if it came directly from the original server |

## 3. IDS and IPS

### Intrusion Detection System (IDS)

- A device or application that **monitors** a network for malicious activity or policy violations.
- It is **listen-only**: it reports to an administrator but **cannot automatically stop** an attack.
- Not adequate for prevention alone, because attackers can exploit vulnerabilities quickly once inside.

### Intrusion Prevention System (IPS)

- Goal: **prevent damage** by stopping an attack as soon as it is discovered, even if that means blocking legitimate traffic out of caution.
- You are informed about the attack while the system is already acting.

### IDS vs IPS

| | IDS | IPS |
|---|-----|-----|
| Role | Detects and alerts | Detects and blocks |
| Takes automatic action | No | Yes |
| Placement | Passive monitoring | Inline with traffic |
| Risk | Attack may continue until someone responds | May block legitimate traffic (false positives) |

## 4. Virtual Private Network (VPN)

- A VPN is an **encrypted connection over the Internet** from a device to a network.
- It prevents eavesdropping and lets users work remotely.
- It extends a corporate network through encrypted connections: traffic is encrypted between the device and the network, so it stays private in transit.
- Traffic travels through an encrypted **tunnel**, and even smartphones and tablets can use it.
- Widely used in corporate environments so offsite employees can securely access company resources.

## How the Mechanisms Work Together

```
Internet --> [Firewall] --> [IDS / IPS] --> Internal network
                 ^                              ^
            Proxy server                  VPN (remote users)
```

No single tool is enough. This matches the layered-defense idea from Chapter 1.

## Key Terms

`firewall` `stateful inspection` `UTM` `NGFW` `proxy server` `forward proxy` `reverse proxy` `IDS` `IPS` `VPN` `tunnel`

## Review Questions

1. What does a firewall do, and where is it placed?
2. Compare the four firewall types.
3. List the five requirements of a next-generation firewall.
4. Explain how a proxy server works and name two benefits.
5. Differentiate forward, open, and reverse proxies.
6. Why can't an IDS stop an attack by itself? How does an IPS differ?
7. What is a VPN tunnel, and why does it protect remote workers?
8. Which mechanism would you use to (a) block a port, (b) alert on suspicious traffic, (c) secure remote access? Explain.