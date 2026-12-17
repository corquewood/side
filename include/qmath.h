#ifndef QMATH_H
#define QMATH_H

#include <math.h>
#include <stddef.h>
#include <qmtypes.h>


struct qmvec3 {
        qmreal x;
        qmreal y;
        qmreal z;
};

struct qmvec4 {
	qmreal x;
	qmreal y;
	qmreal z;
	qmreal w;
};

struct qmmat4 {
        qmreal elem[16]; // idx = (c*4)+r (col major)
};


static inline
qmreal qmdeg2rad(qmreal deg)
{
        return (qmreal)(deg*(QM_PI/180));
}

static inline
qmreal qmrad2deg(qmreal rad)
{
        return (qmreal)(rad*(180/QM_PI));
}


// vec3 here
static inline 
struct qmvec3 qmvec3_zero(void)
{
        return (struct qmvec3){0.0, 0.0, 0.0};
}

static inline 
struct qmvec3 qmvec3_init(qmreal x, qmreal y, qmreal z)
{
        return (struct qmvec3){x, y, z};
}


static inline
qmreal qmvec3_length(struct qmvec3 v)
{
        return qmsqrt(v.x*v.x+v.y*v.y+v.z*v.z);
}


// vec3: operations
static inline 
struct qmvec3 qmvec3_normalize(struct qmvec3 v)
{
        if (v.x == 0.0 && v.y == 0.0 && v.z == 0.0) return qmvec3_zero(); // temporary
        qmreal len = qmvec3_length(v);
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
qmreal qmvec3_dot(struct qmvec3 v, struct qmvec3 vv)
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
struct qmvec4 qmvec4_init(qmreal x, qmreal y, qmreal z, qmreal w)
{
	return (struct qmvec4){x, y, z, w};
}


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

static inline
struct qmmat4 qmmat4_mul(struct qmmat4 m1, struct qmmat4 m2)
{
        struct qmmat4 out;
        for (size_t c=0; c<4; ++c) {
                for (size_t r=0; r<4; ++r) {
                        qmreal sum = 0.0;
                        for (size_t k=0; k<4; ++k) {
                                sum += m1.elem[(k*4)+r] * m2.elem[(c*4)+k];
                        }
                        out.elem[(c*4)+r] = sum;
                }
        }
        return out;
}

static inline
struct qmmat4 qmmat4_trans(qmreal tx, qmreal ty, qmreal tz)
{
        struct qmmat4 tmat = qmmat4_identity();
        tmat.elem[12] = tx; 
        tmat.elem[13] = ty; 
        tmat.elem[14] = tz;
        return tmat;
}

static inline
struct qmmat4 qmmat4_scale(qmreal s1, qmreal s2, qmreal s3)
{
        struct qmmat4 scmat = qmmat4_identity();
        scmat.elem[0] = s1;
        scmat.elem[5] = s2;
        scmat.elem[10] = s3;
        return scmat;
}

static inline
struct qmmat4 qmmat4_rotatex(qmreal deg)
{
	qmreal rad = qmdeg2rad(deg);
	struct qmmat4 rotx = qmmat4_identity();
	rotx.elem[5] = qmcos(rad); rotx.elem[6] = qmsin(rad);
	rotx.elem[9] = -qmsin(rad); rotx.elem[10] = qmcos(rad);
        return rotx;       
}

static inline
struct qmmat4 qmmat4_rotatey(qmreal deg)
{
        qmreal rad = qmdeg2rad(deg);
        struct qmmat4 roty = qmmat4_identity();
        roty.elem[0] = qmcos(rad); roty.elem[2] = -qmsin(rad);
        roty.elem[8] = qmsin(rad); roty.elem[10] = qmcos(rad);
        return roty;
}

static inline
struct qmmat4 qmmat4_rotatez(qmreal deg)
{
        qmreal rad = qmdeg2rad(deg);
        struct qmmat4 rotz = qmmat4_identity();
        rotz.elem[0] = qmcos(rad); rotz.elem[1] = qmsin(rad);
        rotz.elem[4] = -qmsin(rad); rotz.elem[5] = qmcos(rad);
        return rotz;
}


#endif /* QMATH_H */
