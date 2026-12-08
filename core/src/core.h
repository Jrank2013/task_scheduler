//
// Created by Jamario Rankins on 11/28/26.
//

#ifndef JOB_RUNNER_CORE_H
#define JOB_RUNNER_CORE_H

int init_job_runner(char *directory);


struct CharArray {
    int length;
    int capacity;
    char **data;
};

struct CharArray *CharArray_Init(void);

int CharArray_At(const struct CharArray *array, int index, char **output);
int CharArray_Push(struct CharArray *array, char *value);
#endif //JOB_RUNNER_CORE_H
