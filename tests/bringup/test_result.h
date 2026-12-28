#ifndef TEST_RESULT_H_
#define TEST_RESULT_H_

/* Sifir = NOT_RUN: calismamis bir test yanlislikla PASS gorunemez */
typedef enum {
    TEST_NOT_RUN = 0,
    TEST_PASS,
    TEST_FAIL
} test_result_t;

#endif /* TEST_RESULT_H_ */
