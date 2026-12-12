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


static int approx_eq(double a, double b)
{
        return (fabs(a-b) < EPS);
}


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


	printf("%d out of %d passed\n", attempts - fail, attempts);
        return fail != 0;
}
