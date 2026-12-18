#include <qmath.h>
#include <stdint.h>
#include <math.h>
#include <stdio.h>


#define EPS 1e-5
#define CHECK(cond) \
        do { \
                attempts++; \
                if (!(cond)) { \
                        fail++; \
                        printf("FAILED: %s, line %d: %s\n", __FILE__, __LINE__, #cond); \
                } \
} while (0)


static int attempts = 0;
static int fail = 0;

static int approx_eq(qmreal a, qmreal b)
{
        return (qmfabs(a-b) < EPS);
}

static void vec4_print(struct qmvec4 vec)
{
        printf("(%g, %g, %g, %g)\n", vec.x, vec.y, vec.z, vec.w);
}

static _Bool vec4_approx_eq(struct qmvec4 a, struct qmvec4 expect)
{
        if (!(approx_eq(a.x, expect.x) && approx_eq(a.y, expect.y) && approx_eq(a.z, expect.z) && approx_eq(a.w, expect.w))) {
                printf("got (%g, %g, %g, %g)\nexpected (%g, %g, %g, %g)\n", a.x, a.y, a.z, a.w, expect.x, expect.y, expect.z, expect.w);
                return 0;
        }
        return 1;
}

static void mat4_print(struct qmmat4 mat)
{
        for (size_t r=0; r<4; ++r) {
                for (size_t c=0; c<4; ++c) {
                        printf("\t%.3f%s", mat.elem[c*4+r], (c == 3) ? "\n" : "\t");
                }
        }
}

static _Bool mat4_approx_eq(struct qmmat4 a, struct qmmat4 expect)
{
        _Bool ok = 1;
        for (uint8_t i=0; i<16; ++i) {
                if (!approx_eq(a.elem[i], expect.elem[i])) {
                        printf("MISMATCH at elem %d\n", i);
                        ok = 0;
                        break;
                }
        }
        
        if (!ok) {
                printf("got:\n");
                mat4_print(a);
                printf("expected:\n");
                mat4_print(expect);
        }

        return ok;
}



static void test_qmvec3(void);
static void test_qmvec4(void);
static void test_qmmat4(void);


// utter atrocity
int main(void)
{
        test_qmvec3();
        test_qmvec4();
        test_qmmat4();
        
	printf("%d out of %d passed\n", attempts - fail, attempts);
        printf("%d tests failed\n", fail);
        return fail != 0;
}


static void test_qmvec3(void)
{
        printf("qmath.h:  test_qmvec3\n");
        struct qmvec3 x_v = qmvec3_init(1, 0, 0);
        struct qmvec3 y_v = qmvec3_init(0, 1, 0);
        struct qmvec3 cr_v = qmvec3_cross(x_v, y_v);
        struct qmvec3 ncr_v = qmvec3_cross(y_v, x_v);

        CHECK(approx_eq(cr_v.x, 0) && approx_eq(cr_v.y, 0) && approx_eq(cr_v.z, 1));
        CHECK(approx_eq(ncr_v.x, 0) && approx_eq(ncr_v.y, 0) && approx_eq(ncr_v.z, -1));
        CHECK(approx_eq(qmvec3_dot(qmvec3_init(1, 2, 3), qmvec3_init(4, 5, 6)), 32));

        struct qmvec3 norm_v = qmvec3_normalize(qmvec3_init(3, 0, 4));
        struct qmvec3 zero_v = qmvec3_normalize(qmvec3_zero());

        CHECK(approx_eq(norm_v.x, 0.6) && approx_eq(norm_v.y, 0) && approx_eq(norm_v.z, 0.8));
        CHECK(!isnan(zero_v.x) && !isnan(zero_v.y) && !isnan(zero_v.z));
	CHECK(approx_eq(qmvec3_length(qmvec3_normalize(qmvec3_init(1, 2, 3))), 1)); 
}
static void test_qmvec4(void)
{
        printf("qmath.h:  test_qmvec4\n");
        struct qmvec4 v = qmvec4_init(1, 2, 3, 1);
        CHECK(approx_eq(v.x, 1) && approx_eq(v.y, 2) && approx_eq(v.z, 3) && approx_eq(v.w, 1));
}
static void test_qmmat4(void)
{
        printf("qmath.h:  test_qmmat4\n");
        // identity matrix
        struct qmmat4 I = qmmat4_identity();
	for (size_t i=0; i<16; ++i)
		CHECK(approx_eq(I.elem[i], (i%5 == 0) ? 1 : 0));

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

        // identity*matrix = matrix
        struct qmmat4 A;
        for (size_t i=0; i<16; ++i)
                A.elem[i] = i+1;
        struct qmmat4 amuli = qmmat4_mul(A, I);
        struct qmmat4 imula = qmmat4_mul(I, A); 
        for (size_t i=0; i<16; ++i) {
                CHECK(approx_eq(amuli.elem[i], A.elem[i]));
                CHECK(approx_eq(imula.elem[i], A.elem[i]));
        }

        // translation matrices combine via addition
        struct qmmat4 t1 = qmmat4_identity();
        struct qmmat4 t2 = qmmat4_identity();
        struct qmmat4 expected_t3 = qmmat4_identity();
        
        t1.elem[12] = 1; t1.elem[13] = 2; t1.elem[14] = 3;
        t2.elem[12] = 10; t2.elem[13] = 20; t2.elem[14] = 30;
        expected_t3.elem[12] = 11; expected_t3.elem[13] = 22; expected_t3.elem[14] = 33;
        
        struct qmmat4 t3 = qmmat4_mul(t1, t2);

        for (size_t i=0; i<16; ++i) {
                CHECK(approx_eq(t3.elem[i], expected_t3.elem[i]));
        }

        // t*r
        struct qmmat4 translate2 = qmmat4_identity();
        struct qmmat4 rot2 = qmmat4_identity();
        struct qmvec4 point2 = qmvec4_init(1, 0, 0, 1);
        
        translate2.elem[12] = 10;
        rot2.elem[0] = 0; rot2.elem[1] = 1;
        rot2.elem[4] = -1; rot2.elem[5] = 0;

        struct qmvec4 t_rot = qmmat4_mul_qmvec4(qmmat4_mul(translate2, rot2), point2);
        CHECK(approx_eq(t_rot.x, 10) && approx_eq(t_rot.y, 1) && approx_eq(t_rot.z, 0) && approx_eq(t_rot.w, 1));

        // r*t
        struct qmvec4 rot_t = qmmat4_mul_qmvec4(qmmat4_mul(rot2, translate2), point2);
        CHECK(approx_eq(rot_t.x, 0) && approx_eq(rot_t.y, 11) && approx_eq(rot_t.z, 0) && approx_eq(rot_t.w, 1));

        // tr != rt
        CHECK(!(approx_eq(t_rot.x, rot_t.x) && approx_eq(t_rot.y, rot_t.y)));

        // (t*r)*p == t*(r*p), apply rotation per component
        struct qmvec4 step = qmmat4_mul_qmvec4(translate2, qmmat4_mul_qmvec4(rot2, point2));
        CHECK(approx_eq(step.x, t_rot.x) && approx_eq(step.y, t_rot.y) && approx_eq(step.z, t_rot.z));

        // qmmat4_trans
        CHECK(vec4_approx_eq(qmmat4_mul_qmvec4(qmmat4_trans(1, 1, 1), qmvec4_init(1, 0, 0, 1)), qmvec4_init(2, 1, 1, 1)));

        // translating with w=0 must block trans matrix
        CHECK(vec4_approx_eq(qmmat4_mul_qmvec4(qmmat4_trans(1, 1, 1), qmvec4_init(1, 0, 0, 0)), qmvec4_init(1, 0, 0, 0)));

        // qmmat4_scale
        CHECK(vec4_approx_eq(qmmat4_mul_qmvec4(qmmat4_scale(2, 3, 4), qmvec4_init(1, 1, 1, 1)), qmvec4_init(2, 3, 4, 1)));

        // qmmat4_rotatex
        CHECK(vec4_approx_eq(qmmat4_mul_qmvec4(qmmat4_rotatex(90), qmvec4_init(0, 1, 0, 1)), qmvec4_init(0, 0, 1, 1)));
        CHECK(vec4_approx_eq(qmmat4_mul_qmvec4(qmmat4_rotatex(90), qmvec4_init(0, 0, 1, 1)), qmvec4_init(0, -1, 0, 1)));
        CHECK(vec4_approx_eq(qmmat4_mul_qmvec4(qmmat4_rotatex(90), qmvec4_init(1, 0, 0, 1)), qmvec4_init(1, 0, 0, 1)));

        // qmmat4_rotatey
        CHECK(vec4_approx_eq(qmmat4_mul_qmvec4(qmmat4_rotatey(90), qmvec4_init(0, 0, 1, 1)), qmvec4_init(1, 0, 0, 1)));
        CHECK(vec4_approx_eq(qmmat4_mul_qmvec4(qmmat4_rotatey(90), qmvec4_init(1, 0, 0, 1)), qmvec4_init(0, 0, -1, 1)));
        CHECK(vec4_approx_eq(qmmat4_mul_qmvec4(qmmat4_rotatey(90), qmvec4_init(0, 1, 0, 1)), qmvec4_init(0, 1, 0, 1)));

        // qmmat4_rotatez
        CHECK(vec4_approx_eq(qmmat4_mul_qmvec4(qmmat4_rotatez(90), qmvec4_init(1, 0, 0, 1)), qmvec4_init(0, 1, 0, 1)));
        CHECK(vec4_approx_eq(qmmat4_mul_qmvec4(qmmat4_rotatez(90), qmvec4_init(0, 1, 0, 1)), qmvec4_init(-1, 0, 0, 1)));
        CHECK(vec4_approx_eq(qmmat4_mul_qmvec4(qmmat4_rotatez(90), qmvec4_init(0, 0, 1, 1)), qmvec4_init(0, 0, 1, 1)));

        // 30 deg cases
        CHECK(vec4_approx_eq(qmmat4_mul_qmvec4(qmmat4_rotatex(30), qmvec4_init(0, 1, 0, 1)), qmvec4_init(0, 0.866025, 0.50, 1)));
        CHECK(vec4_approx_eq(qmmat4_mul_qmvec4(qmmat4_rotatey(30), qmvec4_init(0, 0, 1, 1)), qmvec4_init(0.50, 0, 0.866025, 1)));
        CHECK(vec4_approx_eq(qmmat4_mul_qmvec4(qmmat4_rotatez(30), qmvec4_init(1, 0, 0, 1)), qmvec4_init(0.866025, 0.5, 0, 1)));

}