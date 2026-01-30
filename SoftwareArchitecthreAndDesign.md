## Types of Software Architecture


### **MONOLITHIC**

### **MODULAR MONOLITH**

### **MICROSERVICES**

### **HEXAGONAL**


## Fundamental System Design Concepts

_mostly related to distributed systems_

* Domain Name System (DNS) – Translates human-friendly website names (like google.com) into IP addresses computers use.

* Load Balancer – Distributes incoming traffic across multiple servers to keep the system fast and reliable.

* API Gateway – A single entry point that routes client requests to backend services in a microservices system.

* CDN (Content Delivery Network) – A network of servers that delivers static content (like images or videos) from locations closer to the user.

* Forward Proxy vs Reverse Proxy – A forward proxy hides the client from the server; a reverse proxy hides the server from the client.


## Railway Oriented Programming

_Railway oriented programming is a model from the functional programming world, which has its dos and don’ts, cans and can’ts which solve categories of concerns elegantly._

- name coined by Scott Wlaschin

## General concepts

* Caching
* Data partitioning
* Database replication
* (Distributed) messaging systems
* Database Indexing
* Distributed File Systems
* Synchronization
* Checksum
* Heartbeat
* Latency vs Throughput
* Availability vs Reliability
* CAP Theorem (consistency, availability, partition tolerance)
* Security
* Data consistency
* Scalability


## Software Modernization

### Strangler Fig pattern

- A strategy that incrementally replaces specific functionalities of a legacy monolithic application with new microservices, rather than performing a high-risk, full-system rewrite.

Concepts:

- Use a facade/proxy layer to intercept requests and re-route them; allows gradual migration of features
- old and new system can co-exist until the old is fully replaced and decomissioned

Disadvantages/Challenges:

- data consistency between old and new databases
- increased complexity: need to maintain 2 systems instead of 1
- discipline: requires long-term commitment until full deployment of new/decomissioning of old system
