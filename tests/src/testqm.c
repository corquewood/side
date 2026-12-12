#include <qmath.h>
#include <math.h>
#include <stdio.h>


#define EPS 1e-5
#define CHECK(cond) \
        do { \
                attempts++; \
                if (!(cond)) { \
                        fail++; \
                        printf("FAILED: %s:%d: %s\n", __FILE__, __LINE__, #cond); \
                } \
} while (0)


static int attempts = 0;
static int fail = 0;


static int approx_eq(qmreal a, qmreal b)
{
        return (fabs(a-b) < EPS);
}


// TODO: fix ultra mega super retarded slop
int main(void)
{
        struct qmvec3 x_v = qmvec3_init(1, 0, 0);        
        struct qmvec3 y_v = qmvec3_init(0, 1, 0);

        struct qmvec3 cr_v = qmvec3_cross(x_v, y_v);
        struct qmvec3 ncr_v = qmvec3_cross(y_v, x_v);

        CHECK(approx_eq(cr_v.x, 0) && approx_eq(cr_v.y, 0) && approx_eq(cr_v.z, 1)); // cross test
        CHECK(approx_eq(ncr_v.x, 0) && approx_eq(ncr_v.y, 0) && approx_eq(ncr_v.z, -1)); // reversed cr_v test 
        CHECK(approx_eq(qmvec3_dot(qmvec3_init(1, 2, 3), qmvec3_init(4, 5, 6)), 32)); // dot test


        struct qmvec3 norm_v = qmvec3_normalize(qmvec3_init(3, 0, 4));
        struct qmvec3 zero_v = qmvec3_normalize(qmvec3_zero());

        CHECK(approx_eq(norm_v.x, 0.6) && approx_eq(norm_v.y, 0) && approx_eq(norm_v.z, 0.8)); // normalized test
        CHECK(!isnan(zero_v.x) && !isnan(zero_v.y) && !isnan(zero_v.z)); // normalized zero vec test
	CHECK(approx_eq(qmvec3_length(qmvec3_normalize(qmvec3_init(1, 2, 3))), 1)); // vec len test
        
	
	struct qmmat4 I = qmmat4_identity();
	for (size_t i=0; i<16; ++i) {
		CHECK(approx_eq(I.elem[i], (i%5 == 0) ? 1 : 0)); // identity matrix test
	}

        // identity * vector = vector
	struct qmvec4 point = {1, 2, 3, 1};
	struct qmvec4 prime = qmmat4_mul_qmvec4(qmmat4_identity(), point);
	CHECK(approx_eq(prime.x, 1) && approx_eq(prime.y, 2) && approx_eq(prime.z, 3) && approx_eq(prime.w, 1));

        // translating a vector (tx = 10)
        struct qmmat4 translate = qmmat4_identity();
        translate.elem[12] = 10;
        prime = qmmat4_mul_qmvec4(translate, point);
        CHECK(approx_eq(prime.x, 11) && approx_eq(prime.y, 2) && approx_eq(prime.z, 3) && approx_eq(prime.w, 1));

        // same translation but direction vector i.e dir.w=0
        struct qmvec4 dir = {1, 2, 3, 0};
        prime = qmmat4_mul_qmvec4(translate, dir);
        CHECK(approx_eq(prime.x, 1) && approx_eq(prime.y, 2) && approx_eq(prime.z, 3) && approx_eq(prime.w, 0));

        // scale, diag * (1, 1, 1, 1) -> (2, 3, 4, 1)
        struct qmmat4 diag = qmmat4_identity();
        diag.elem[0] = 2;
        diag.elem[5] = 3;
        diag.elem[10] = 4;
        prime = qmmat4_mul_qmvec4(diag, qmvec4_init(1, 1, 1, 1));
        CHECK(approx_eq(prime.x, 2) && approx_eq(prime.y, 3) && approx_eq(prime.z, 4) && approx_eq(prime.w, 1));

        // test for mix up between rows and cols
        struct qmmat4 rot = qmmat4_identity();
        rot.elem[0] = 0; rot.elem[1] = 1;
        rot.elem[4] = -1; rot.elem[5] = 0;
        prime = qmmat4_mul_qmvec4(rot, qmvec4_init(1, 0, 0, 1));
        CHECK(approx_eq(prime.x, 0) && approx_eq(prime.y, 1) && approx_eq(prime.z, 0) && approx_eq(prime.w, 1));

	printf("%d out of %d passed\n", attempts - fail, attempts);
        return fail != 0;
}
