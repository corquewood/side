#ifndef QMTYPES_H
#define QMTYPES_H


#ifdef QM_USEFLOATS
	typedef float qmreal;
#       define QM_PI  3.14159265358979323846264338327950288f
#       define qmsqrt sqrtf
#       define qmsin  sinf
#	define qmcos  cosf
#	define qmtan  tanf
#else
	typedef double qmreal;
#	define QM_PI   3.14159265358979323846264338327950288
#	define qmsqrt  sqrt
#	define qmsin   sin
#	define qmcos   cos
#	define qmtan   tan
#endif


#endif /* QMTYPES_H */
