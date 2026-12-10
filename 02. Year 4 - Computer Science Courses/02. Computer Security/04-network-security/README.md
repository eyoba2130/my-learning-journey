# Chapter 4: Network Security

> Slides 112-142

## Overview

Network security revolves around three connected terms: **vulnerabilities, threats, and attacks**. This chapter explains each, then covers the protocols that protect data as it travels across networks, including wireless networks.

## 1. Vulnerabilities, Threats, Attacks

| Term | Meaning |
|------|---------|
| **Threat** | Any potential occurrence, malicious or not, that could harm an asset |
| **Vulnerability** | A weakness that makes a threat possible (poor design, configuration mistakes, insecure coding) |
| **Attack** | An action that exploits a vulnerability or carries out a threat (malicious input, flooding a network) |

### Threat vs attack

- A threat can be intentional or unintentional; an attack is always **intentional**.
- A threat is a circumstance with the *potential* to cause damage; an attack is an *attempt* to cause damage.
- A threat does not mean data was altered, while an attack means there is a chance it will be.

## 2. Vulnerabilities

A vulnerability is a weakness inherent in every network and device: routers, switches, desktops, servers, and even security devices. It is hard to test an application against every possible intrusion, so any discovered vulnerability must be addressed. Networks are typically affected by three kinds:

1. **Technology weaknesses:** flaws in protocols, operating systems, and network equipment.
2. **Configuration weaknesses:** insecure defaults, weak passwords, misconfigured services.
3. **Security policy weaknesses:** missing or unenforced rules and procedures.

## 3. Threats

Four primary classes of threats to network security:

| Class | Description |
|-------|-------------|
| **Unstructured** | Carried out by inexperienced individuals using readily available tools |
| **Structured** | Carried out by skilled, motivated, well-organized attackers |
| **External** | Come from outside the organization |
| **Internal** | Come from someone inside, such as an employee with access |

## 4. Network Security Protocols

Internet security protocols protect the **security and integrity of data** sent over the internet.

### IPsec (Internet Protocol Security)

- Protocol suite that secures data over public networks at the **IP layer**.
- Encrypts and authenticates network packets.
- Components: **ESP** (encrypts and authenticates data), **AH** (integrity and anti-replay), **IKE** (establishes shared keys and security associations).
- Used for VPNs and tunneling.

### SSL and TLS

- **SSL** (Secure Sockets Layer) protects confidentiality and integrity, sitting between the application and transport layers. It had early flaws and was replaced by **TLS** (Transport Layer Security).
- SSL has three sub-protocols: **Handshake, Record, and Alert**.
- TLS generates a master secret (a key for encryption between client and server) and is used to encrypt communication between servers, web browsers, email, and more.
- Sites using TLS show **HTTPS** instead of HTTP.

> **Modern note:** SSL is deprecated; TLS is what secures the web today.

### HTTP and HTTPS (OSI layer 7)

- **HTTP** defines rules for web file transfers and runs on top of the internet protocol suite.
- **HTTPS** is the secure version, protecting browser-to-website communication and helping prevent DNS spoofing and man-in-the-middle attacks.

### Kerberos (OSI layer 7)

- A network authentication protocol for untrusted networks, using **secret-key cryptography**.
- Supports one-way or mutual authentication between clients and servers.
- Windows uses Kerberos as its default authentication protocol, and it is a key part of Active Directory.

### Application layer security

- Protects web applications at layer 7. Because this layer is closest to the user, it has the **largest attack surface**.
- Example attacks: DDoS, HTTP floods, SQL injection, cross-site scripting, parameter tampering, Slowloris.
- Poor application security can cause performance problems, data theft, or even a network outage.

## 5. Wireless Security

Wireless security prevents unauthorized access to computers or data over wireless networks and protects the network itself. The most common type is Wi-Fi security.

| Standard | Notes |
|----------|-------|
| **WEP** | Old 1997 IEEE 802.11 standard; notoriously weak, and passwords can be cracked in minutes with basic tools |
| **WPA** | Replaced WEP in 2003 as a quick improvement |
| **WPA2** | The current standard in the slides; some older hardware cannot support it without a firmware upgrade or replacement |

Enterprises often add certificate-based authentication of connecting devices.

> **Modern note:** WPA3 now exists and is the newest Wi-Fi security standard.

## Key Terms

`threat` `vulnerability` `attack` `unstructured threat` `structured threat` `IPsec` `ESP` `AH` `IKE` `SSL` `TLS` `HTTPS` `Kerberos` `application layer security` `WEP` `WPA2`

## Review Questions

1. Differentiate between a threat, a vulnerability, and an attack.
2. What are the three types of network vulnerabilities? Give an example of each.
3. Explain the four classes of network threats.
4. What roles do ESP, AH, and IKE play in IPsec?
5. Why was SSL replaced by TLS?
6. How does HTTPS help against man-in-the-middle attacks?
7. Why is the application layer the biggest attack surface? Name three attacks that target it.
8. Why is WEP considered insecure, and how do WPA and WPA2 improve on it?