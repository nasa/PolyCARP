PolyCARP (Algorithms and Software for Computations with Polygons) 
------------------------------------------------------

Release: C++ - March 18, 2017

Copyright: Copyright (c) 2014 United States Government as represented by 
the National Aeronautics and Space Administration.  No copyright 
is claimed in the United States under Title 17, U.S.Code. All Other 
Rights Reserved.

Description of Files
--------------------

* [`src`](src): Directory of C++ code. 
* [`doc`](doc): Directory of documentation.
* [`PolycarpExample.cpp`](src/PolycarpExample.cpp): Example application.
* [`Makefile`](Makefile):  Unix make file to compile example application.

Compiling example applications
------------------------------

To produce binary files and compile example application
in a Unix environment, type

```
$ make 
```

The Makefile compiles with `-ffp-contract=off`. If you use a different
build system, add this option for GCC and clang. Without it, the
compiler can use fused multiply-add operations, and some results can
be different from the Java version.

Running example applications
----------------------------

To run the example application in a Unix environment, type

```
$ ./PolycarpExample
```

### Contact 

[Cesar A. Munoz](http://shemesh.larc.nasa.gov/people/cam) (cesar.a.munoz@nasa.gov) 

