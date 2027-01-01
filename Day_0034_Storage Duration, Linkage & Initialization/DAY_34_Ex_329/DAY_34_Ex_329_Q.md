Exercise 329 — Scope, Linkage and Object Identity

Objective: 
	Compare private objects across translation units with a shared external object.
	
-Declaration										Linkage
File-scope static int count;						Internal
File-scope int count;								External
Block-scope int count;								None
extern int count; referring to an external object	External

Complete project: 
	identity.h, a.c, b.c, main.c.

Actual output:
	Private identities distinct; external identity shared: PASS


Application: 
	Encapsulating driver state and sharing configuration across firmware modules.