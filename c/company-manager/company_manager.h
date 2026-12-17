// Constants, types and prototypes for the company/project manager.

#ifndef COMPANY_MANAGER_H
#define COMPANY_MANAGER_H

#define MAX_WORKERS 50
#define MAX_PROJECTS 100
#define MAX_PROJECT_WORKERS 4
#define EXIST 1
#define NOT_EXIST 0
#define ERROR 1
#define NEXT_CHAR 2
#define NEXT_OBJECT 1
#define ARRAY_INDEX 1
#define FIRST_INDEX 0
#define LIST_FIRST_INDEX 1
#define MATCH_INDEX 0
#define STR_END_INDEX 1

#define JOIN_COMPANY_OPTION 1
#define OPEN_PROJECT_OPTION 2
#define JOIN_PROJECT_OPTION 3
#define DISPLAY_PROJECTS_OPTION 4
#define DISPLAY_WORKERS_OPTION 5
#define WORK_ON_PROJECTS_OPTION 6
#define LEAVE_COMPANY_OPTION 7
#define EXIT_OPTION 8

typedef struct Worker Worker;
typedef struct FeatureNode FeatureNode;
typedef struct Project Project;

struct Worker
{
    char *name;
    Project **projects;
    int projectCount;
};

struct FeatureNode
{
    char *feature;
    struct FeatureNode *next;
};

struct Project
{
    char *name;
    Worker **workers;
    int workerCount;
    FeatureNode *features;
};

void menu(void);
void clearInputBuffer(void);
char *getChars(void);
int isStringEmpty(const char *name);
int isWorkerNameExists(Worker *workers[], int workerCount, const char *name);
int isProjectNameExists(Project *projects[], int projectCount, const char *name);
int isFeatureExists(FeatureNode *head, const char *featureName);
void joinCompany(Worker *workers[], int *workerCount, char *name);
void openNewProject(Worker *workers[], int workerCount, Project *projects[], int *projectCount);
void workerJoinsProject(Worker *workers[], int workerCount, Project *projects[], int projectCount);
void addWorkerToProject(Worker *worker, Project *project);
void displayWorkers(Worker *workers[], int workerCount);
void displayProjects(Project *projects[], int projectCount);
void printFeatures(FeatureNode *features);
void displayAllProjects(Project *projects[], int projectCount);
void displayAllWorkers(Worker *workers[], int workerCount);
void workOnProject(Worker *workers[], int workerCount, int projectCount);
void addFeatureToProject(Project *project, char *featureName);
void removeFeatureFromProject(Project *project, char *featureName);
void leaveCompany(Worker *workers[], int *workerCount, Project *projects[], int *projectCount);
void freeProject(Project *project, int *projectCount);
void freeWorker(Worker *workers[],Worker *worker, int *workerCount,Project *projects[], int *projectCount);
void freeFeatures(FeatureNode *head);
void organizeProjects(Project *projects[], Project *project , int projectCount);
void organizeWorkers(Worker *workers[],Worker *worker, int workerCount);
void freeAllAllocations(Worker *workers[], int *workerCount, Project *projects[], int *projectCount);

#endif // COMPANY_MANAGER_H
