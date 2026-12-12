#ifndef QMATH_H
#define QMATH_H

#include <math.h>


struct qmvec3 {
        double x;
        double y;
        double z;
};

struct qmvec4 {
	double x;
	double y;
	double z;
	double w;
};


struct qmmat4{
        double elem[16]; // idx = (c*4)+r (col major)
};


// vec3 here
static inline 
struct qmvec3 qmvec3_zero(void)
{
        return (struct qmvec3){0.0, 0.0, 0.0};
}

static inline 
struct qmvec3 qmvec3_init(double x, double y, double z)
{
        return (struct qmvec3){x, y, z};
}


static inline
double qmvec3_length(struct qmvec3 v)
{
        return sqrt(v.x*v.x+v.y*v.y+v.z*v.z);
}


// vec3: operations
static inline 
struct qmvec3 qmvec3_normalize(struct qmvec3 v)
{
        if (v.x == 0.0 && v.y == 0.0 && v.z == 0.0) return qmvec3_zero(); // temporary
        double len = qmvec3_length(v);
        return (struct qmvec3){
		v.x/len, 
		v.y/len, 
		v.z/len
	};
}

static inline 
struct qmvec3 qmvec3_add(struct qmvec3 v, struct qmvec3 vv)
{
        return (struct qmvec3){
		v.x+vv.x, 
		v.y+vv.y, 
		v.z+vv.z
	};
}

static inline 
struct qmvec3 qmvec3_sub(struct qmvec3 v, struct qmvec3 vv)
{
        return (struct qmvec3){
		v.x-vv.x, 
		v.y-vv.y, 
		v.z-vv.z
	};
}

static inline 
double qmvec3_dot(struct qmvec3 v, struct qmvec3 vv)
{
        return (v.x*vv.x)+(v.y*vv.y)+(v.z*vv.z);
}

static inline 
struct qmvec3 qmvec3_cross(struct qmvec3 v, struct qmvec3 vv)
{
        return (struct qmvec3){
		v.y*vv.z - v.z*vv.y, 
		v.z*vv.x - v.x*vv.z, 
		v.x*vv.y - v.y*vv.x
	};
}

// vec4
static inline
struct qmvec4 qmvec4_init(double x, double y, double z, double w)
{
	return (struct qmvec4){x, y, z, w};}


// mat4
static inline
struct qmmat4 qmmat4_identity(void)
{
	struct qmmat4 m = {
		.elem = {1, 0, 0, 0, 
			 0, 1, 0, 0, 
			 0, 0, 1, 0, 
			 0, 0, 0, 1
		}
	};
	return m;
}

static inline
struct qmvec4 qmmat4_mul_qmvec4(struct qmmat4 m, struct qmvec4 v)
{
	return (struct qmvec4){
		.x = (m.elem[0]*v.x + m.elem[4]*v.y + m.elem[8]*v.z + m.elem[12]*v.w),
		.y = (m.elem[1]*v.x + m.elem[5]*v.y + m.elem[9]*v.z + m.elem[13]*v.w),
		.z = (m.elem[2]*v.x + m.elem[6]*v.y + m.elem[10]*v.z + m.elem[14]*v.w),
		.w = (m.elem[3]*v.x + m.elem[7]*v.y + m.elem[11]*v.z + m.elem[15]*v.w)
	};
}

#endif /* QMATH_H */
