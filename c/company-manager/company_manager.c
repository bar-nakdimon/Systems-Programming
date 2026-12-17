// Interactive company/project manager built on dynamically allocated structures.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "company_manager.h"

int main(void){
    Worker *workers[MAX_WORKERS];
    Project *projects[MAX_PROJECTS];
    int workerCount = 0, projectCount = 0;
    char *workerName;
    int choice;
    do {
        menu();
        scanf("%d",&choice);
        switch (choice) {
            case JOIN_COMPANY_OPTION:
                printf("Enter the name of the new worker: ");
                //Clear input buffer before every "getChars()"
                clearInputBuffer();
                workerName = getChars();
                //If the given name is not already taken - join the company
                if(!isWorkerNameExists(workers,workerCount,workerName))
                    joinCompany(workers,&workerCount,workerName);
                else{
                    printf("There is not enough space in this company for both of us\n");
                    free(workerName);
                }
                break;
            case OPEN_PROJECT_OPTION:
                openNewProject(workers, workerCount, projects, &projectCount);
                break;
            case JOIN_PROJECT_OPTION:
                workerJoinsProject(workers,workerCount,projects,projectCount);
                break;
            case DISPLAY_PROJECTS_OPTION:
                displayAllProjects(projects, projectCount);
                break;
            case DISPLAY_WORKERS_OPTION:
                displayAllWorkers(workers, workerCount);
                break;
            case WORK_ON_PROJECTS_OPTION:
                workOnProject(workers, workerCount, projectCount);
                break;
            case LEAVE_COMPANY_OPTION:
                leaveCompany(workers, &workerCount, projects, &projectCount);
                break;
            case EXIT_OPTION:
                printf("Exiting...");
                //Free all before exiting the program
                freeAllAllocations(workers,&workerCount,projects,&projectCount);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != EXIT_OPTION);
}

void menu(){
    printf("Welcome!\nPlease select the desired option:\n");
    printf("1. Join the company\n");
    printf("2. Open a new project\n");
    printf("3. Join an existing project\n");
    printf("4. See what projects are in work\n");
    printf("5. See which people are in what projects\n");
    printf("6. Work on existing project\n");
    printf("7. Leave the company\n");
    printf("8. Exit\n");
    printf("Enter your choice: ");
}
//Clear the remain input buffer
void clearInputBuffer(){
    char c = ' ';
    //clear every char until reach to '\n' - means end of last input
    while (c != '\n'){
        scanf("%c",&c);
    }
}
//Scan str from input by 1 char every iteration
char *getChars(){
    //allocate memory for the first char in name
    char *name = (char*)calloc(1,sizeof(char));
    //Allocation failed
    if(name == NULL)
        exit(ERROR);
    char c = ' ';
    int count = 0;
    //scan input until reach to '\n' - means end of the input
    while (c != '\n'){
        scanf("%c",&c);
        if(c == '\n'){
            //put '\0' in last char when reach to '\n' ('\0' means end of string)
            *(name+count) = '\0';
            return name;
        }
        else{
            //Add the char from input to its correct index in the name
            *(name+count) = c;
            //realloc to the memory allocation - another char each iteration
            name = (char*)realloc(name,(sizeof(char)*(count+NEXT_CHAR)));
            if(name == NULL)
                exit(ERROR);
            //count every char input - iterations
            count++;
        }
    }
    return name;
}
//Check if the worker's name exist in workers[]
int isWorkerNameExists(Worker *workers[], int workerCount, const char *name){
    for (int i = 0; i < workerCount; ++i) {
        //Match - return exist
        if(!strcmp(name,workers[i]->name))
            return EXIST;
    }
    return NOT_EXIST;
}
//Add worker to the company
void joinCompany(Worker *workers[], int *workerCount, char *name){
    if(*workerCount < MAX_WORKERS){
        //Allocate memory for worker
        workers[*workerCount] = (Worker*)calloc(1,sizeof(Worker));
        if(workers[*workerCount] == NULL)
            exit(ERROR);
        //Allocate memory for the new worker's name and copy the given name
        workers[*workerCount]->name = (char*)calloc(1, sizeof(char)* (strlen(name)+STR_END_INDEX));
        if(workers[*workerCount]->name == NULL)
            exit(ERROR);
        strcpy(workers[*workerCount]->name,name);
        //Add this worker to the company's workers count
        (*workerCount)++;
    }
    else
        printf("There is no space for new workers in the company.\n");
    //Done using name - free (allocated in getChars())
    free(name);
}
//Display - print list of all the workers in the company
void displayWorkers(Worker *workers[], int workerCount){
    for (int i = 0; i < workerCount; ++i) {
        printf("%d. %s\n", i+ARRAY_INDEX, workers[i]->name);
    }
}
//Check if the project's name exist in projects[]
int isProjectNameExists(Project *projects[], int projectCount, const char *name){
    for (int i = 0; i < projectCount; ++i) {
        //Match - return exist
        if(!strcmp(name,projects[i]->name))
            return EXIST;
    }
    return NOT_EXIST;
}
//Worker opens new project
void openNewProject(Worker *workers[], int workerCount, Project *projects[], int *projectCount){
    if(*projectCount >= MAX_PROJECTS){
        printf("There is no space for new projects in the company.\n");
        return;
    }
    if(workerCount == 0){
        printf("There are no workers in the company yet, please join the company first.\n");
        return;
    }
    char *projectName;
    int workerNum;

    printf("Who are you? Choose a number:\n");
    displayWorkers(workers,workerCount);
    printf("Enter your choice: ");
    //Choosing which worker will open the new project
    scanf("%d",&workerNum);
    //Input not valid - number of worker chosen not from the list
    if(workerNum > workerCount|| workerNum < LIST_FIRST_INDEX){
        printf("Invalid choice.\n");
        return;
    }
    printf("Enter the name of the new project: ");
    //Cleat input buffer and scan the name from the input
    clearInputBuffer();
    projectName = getChars();
    //Check if the name for the new project already taken
    if(isProjectNameExists(projects,*projectCount,projectName)) {
        printf("A project with this name already exists.\nBetter be more creative\n");
        free(projectName);
        return;
    }
    //Allocate memory for the new project in the projects array
    projects[*projectCount] = (Project*)calloc(1,sizeof(Project));
    if(projects[*projectCount] == NULL)
        exit(ERROR);
    //Allocate memory for the new project's name and copy the given name
    projects[*projectCount]->name = (char*)calloc(1, sizeof(char)* (strlen(projectName)+STR_END_INDEX));
    if(projects[*projectCount]->name == NULL)
        exit(ERROR);
    strcpy(projects[*projectCount]->name,projectName);
    //Done using name - free (allocated in getChars())
    free(projectName);
    //Allocate memory for the workers array in the new project
    projects[*projectCount]->workers = (Worker **)calloc(1,sizeof(Worker*));
    if(projects[*projectCount]->workers == NULL)
        exit(ERROR);
    //Put the pointer to the worker who open the project in the first index at the workers array of the new project
    projects[*projectCount]->workers[FIRST_INDEX] = workers[workerNum-ARRAY_INDEX];
    //Add the new project to the worker's projects array
    addWorkerToProject(workers[workerNum-ARRAY_INDEX], projects[*projectCount]);
    //Add this project to the company's projects count
    (*projectCount)++;
}
//Add the project to the worker's projects
void addWorkerToProject(Worker *worker, Project *project){
    //Allocate memory to the new project in the worker's projects array
    //if worker has 0 projects - allocate new memory to the project
    if(worker->projectCount == 0)
        worker->projects =
                (Project **)calloc(1,sizeof(Project*));
    else
        //worker has already at least 1 project - allocate memory with realloc to add 1 more space for the new project
        worker->projects =
                (Project **)realloc(worker->projects, sizeof(Project*)*(worker->projectCount+NEXT_OBJECT));
    if(worker->projects == NULL)
        exit(ERROR);
    //Pointing the new project in the correct index in the worker's projects array
    worker->projects[worker->projectCount] = project;
    //Add this worker to the project's worker count
    project->workerCount++;
    //Add this project to the worker's project count
    worker->projectCount++;
}
//Display - print list of all the projects ,with the number of workers on it
void displayProjects(Project *projects[], int projectCount){
    for (int i = 0; i < projectCount; ++i) {
        printf("%d. %s (Workers: %d)\n", i+ARRAY_INDEX, projects[i]->name, projects[i]->workerCount);
    }
}
//Add worker to existing project
void workerJoinsProject(Worker *workers[], int workerCount, Project *projects[], int projectCount){
    int workerNum, projectNum;
    if(workerCount == 0){
        printf("There are no workers in the company yet, please join the company first.\n");
        return;
    }
    if(projectCount == 0){
        printf("There are no projects in the company yet, please create one first.\n");
        return;
    }
    printf("Select a worker to join a project:\n");
    displayWorkers(workers,workerCount);
    printf("Enter the worker's number: ");
    scanf("%d",&workerNum);
    //Input not valid - number of worker chosen not from the list
    if(workerNum > workerCount || workerNum < LIST_FIRST_INDEX){
        printf("Invalid choice.\n");
        return;
    }
    printf("Select a project to join:\n");
    displayProjects(projects,projectCount);
    printf("Enter the project's number: ");
    scanf("%d",&projectNum);
    //Input not valid - number of project chosen not from the list
    if(projectNum > projectCount || projectNum < LIST_FIRST_INDEX){
        printf("Invalid choice.\n");
        return;
    }
    //Check if the selected worker already work on this selected project
    if(isWorkerNameExists(projects[projectNum-ARRAY_INDEX]->workers, projects[projectNum-ARRAY_INDEX]->workerCount, workers[workerNum-ARRAY_INDEX]->name))
        printf("This worker is already part of the project '%s'.\n",projects[projectNum-ARRAY_INDEX]->name);
    //The selected project is not full
    else if(projects[projectNum-ARRAY_INDEX]->workerCount < MAX_PROJECT_WORKERS){
        //Allocate memory with realloc - increase the project's workers array by 1
        projects[projectNum-ARRAY_INDEX]->workers = (Worker **)
                realloc(projects[projectNum-ARRAY_INDEX]->workers,
                        sizeof(Worker*)*(projects[projectNum-ARRAY_INDEX]->workerCount+NEXT_OBJECT));
        if(projects[projectNum-ARRAY_INDEX]->workers == NULL)
            exit(ERROR);
        //Pointing the new worker in the correct index in the project's workers array
        projects[projectNum-ARRAY_INDEX]->workers[projects[projectNum-ARRAY_INDEX]->workerCount] = workers[workerNum-ARRAY_INDEX];
        //Add this project to the worker's projects array
        addWorkerToProject(workers[workerNum-ARRAY_INDEX], projects[projectNum-ARRAY_INDEX]);
    }
    else{
        printf("Project is full.\n");
        return;
    }
}
//Display - print list of all the projects. Each project prints the workers on it and the features it has
void displayAllProjects(Project *projects[], int projectCount){
    if(projectCount ==  0){
        printf("There are no projects to display.\n");
        return;
    }
    for (int i = 0; i < projectCount; ++i) {
        printf("Project: %s\n",projects[i]->name);
        printf("Workers in this project:\n");
        for (int j = 0; j < projects[i]->workerCount; ++j) {
            printf("- %s\n",projects[i]->workers[j]->name);
        }
        printf("Features of the project:\n");
        if(projects[i]->features != NULL)
            printFeatures(projects[i]->features);
        else
            printf("No features\n");
        printf("\n");
    }
}
//Print all the features on the linked list
void printFeatures(FeatureNode *features){
    FeatureNode *temp = features;
    //Stop when reach to NULL - last feature
    while (temp != NULL){
        printf("%s\n",temp->feature);
        //Move to the next node
        temp = temp->next;
    }
}
//Display - print all the workers. Each worker with the projects names he works on
void displayAllWorkers(Worker *workers[], int workerCount){
    if(workerCount ==  0){
        printf("There are no workers to display.\n");
        return;
    }
    //Print every worker from the company's workers[]
    for (int i = 0; i < workerCount; ++i) {
        printf("Worker: %s\n",workers[i]->name);
        //Worker not working on any project
        if(workers[i]->projectCount == 0){
            printf("  Not involved in any projects.\n");
        }
        else
            printf("Projects this worker is involved in:\n");
        //Print all the projects the worker working on
        for (int j = 0; j < workers[i]->projectCount; ++j) {
            printf("- %s\n", workers[i]->projects[j]->name);
        }
        printf("\n");
    }
}
//Check if the name given is on the features nodes
int isFeatureExists(FeatureNode *head, const char *featureName){
    FeatureNode *temp = head;
    while (temp != NULL){
        //Match - return exist
        if (!strcmp(temp->feature,featureName))
            return EXIST;
        //Move to the next node
        temp = temp->next;
    }
    return NOT_EXIST;
}
//Adding a feature to existing project
void addFeatureToProject(Project *project, char *featureName){
    //temp - temporary variable to work on
    FeatureNode *temp = project->features;
    //Allocate memory to the new feature
    FeatureNode *new = (FeatureNode *) calloc(1, sizeof(FeatureNode));
    if(new == NULL)
        exit(ERROR);
    //Allocate memory for the new feature's name and copy the given name
    new->feature = (char*)calloc(1, sizeof(char)* (strlen(featureName)+STR_END_INDEX));
    if(new->feature == NULL)
        exit(ERROR);
    strcpy(new->feature,featureName);
    //Done using featureName - free (allocated in getChars())
    free(featureName);
    //Point to next to NULL - will be the last feature
    new->next = NULL;
    //Project has no feature - pointing the new one to the first
    if(temp == NULL){
        project->features = new;
        return;
    }
    //Stop when reach to the last feature on the project's features
    while (temp->next != NULL){
        temp = temp->next;
    }
    //Pointing the last feature's next - to the new feature
    temp->next = new;
}
//Remove a feature from the project's features
void removeFeatureFromProject(Project *project, char *featureName){
    //temp - temporary variable to work on, prev - will use to point to the previous feature
    FeatureNode *temp = project->features, *prev;
    //Match - found the feature with the given name (the first node)
    if (temp != NULL && strcmp(temp->feature,featureName) == MATCH_INDEX) {
        //Skip this feature's node
        project->features = temp->next;
        //Free this feature
        free(temp->feature);
        free(temp);
        return;
    }
    //Stop when temp's feature's name match to the given name
    while (temp != NULL && strcmp(temp->feature,featureName) != MATCH_INDEX) {
        //prev - point to the previous feature
        prev = temp;
        //Move temp to the next node
        temp = temp->next;
    }
    //The given name not been found
    if (temp == NULL)
        return;
    //The given name found - temp's feature
    //Skip the node temp pointing
    prev->next = temp->next;
    //Free this feature
    free(temp->feature);
    free(temp);
}
//Work on project - add or remove features
void workOnProject(Worker *workers[], int workerCount, int projectCount){
    int workerNum,projectNum;
    char *str, *featureName;

    if(workerCount == 0){
        printf("There are no workers in the company yet, please join the company first.\n");
        return;
    }
    if(projectCount == 0){
        printf("There are no projects in the company yet, please create one first.\n");
        return;
    }
    printf("Select a worker:\n");
    displayWorkers(workers,workerCount);
    printf("Enter the worker's number: ");
    scanf("%d",&workerNum);
    //Input not valid - number of worker chosen not from the list
    if(workerNum > workerCount || workerNum < LIST_FIRST_INDEX){
        printf("Invalid choice.\n");
        return;
    }
    //The selected worker has no projects
    if(workers[workerNum-ARRAY_INDEX]->projectCount == 0)
        printf("This worker is not involved in any projects.\n");
    else{
        printf("Select a project:\n");
        //Prints list of all the worker's projects
        for (int i = 0; i < workers[workerNum-ARRAY_INDEX]->projectCount; ++i) {
            printf("%d. %s\n", i+ARRAY_INDEX, workers[workerNum-ARRAY_INDEX]->projects[i]->name);
        }
        printf("Enter the project number: ");
        scanf("%d",&projectNum);
        //Input not valid - number of project chosen not from the list
        if(projectNum > workers[workerNum-ARRAY_INDEX]->projectCount || projectNum < LIST_FIRST_INDEX){
            printf("Invalid choice.\n");
            return;
        }
        printf("Do you want to add or remove a feature? (add/remove): ");
        //Cleat input buffer and scan the option from the input
        clearInputBuffer();
        str = getChars();
        //Input = "add" or "add\r"(CRLF) - add new feature
        if(!strcmp(str,"add") || !strcmp(str,"add\r")){
            //Done using str - free (allocated in getChars())
            free(str);
            printf("Enter the new feature: ");
            //Scan the name from the input
            featureName = getChars();
            //Feature with this name already exist in this project - not good
            if(isFeatureExists(workers[workerNum-ARRAY_INDEX]->projects[projectNum-ARRAY_INDEX]->features,featureName)){
                printf("This feature is already on this project.\n");
                //Done using featureName - free (allocated in getChars())
                free(featureName);
            }
            else
                //Add this feature to the selected project
                addFeatureToProject(workers[workerNum-ARRAY_INDEX]->projects[projectNum-ARRAY_INDEX],featureName);
        }
        //Input = "remove" or "remove\r"(CRLF) - remove an exising feature
        else if(!strcmp(str,"remove")|| !strcmp(str,"remove\r")){
            //Done using str - free (allocated in getChars())
            free(str);
            printf("Select a feature to remove: ");
            //Scan the name from the input
            featureName = getChars();
            //Feature with this name exist in this project - good
            if(isFeatureExists(workers[workerNum-ARRAY_INDEX]->projects[projectNum-ARRAY_INDEX]->features,featureName))
                //Remove this feature from the selected project
                removeFeatureFromProject(workers[workerNum-ARRAY_INDEX]->projects[projectNum-ARRAY_INDEX],featureName);
            else
                printf("This feature is not on this project.\n");
            //Done using featureName - free (allocated in getChars())
            free(featureName);
        }
        //Input is not "add" or "remove" - not valid
        else{
            printf("Invalid choice.\n");
            //Done using str - free (allocated in getChars())
            free(str);
            return;
        }
    }
}
//Recursive function - Free all the features from the given node
void freeFeatures(FeatureNode *head){
    //End of the linked list - return to the previous call (if it doesn't have one - exit)
    if (head == NULL)
        return;
    //More features in the list - stop when reach to the last node(not NULL)
    if(head->next != NULL)
        //Call recursive for this function with the next node
        freeFeatures(head->next);
    //Reach here with the last node and free it
    free(head->feature);
    free(head);
    //Return to the previous call (if it doesn't have one - exit)
}
//Free the given project
void freeProject(Project *project, int *projectCount){
    if(project == NULL)
        return;
    //Free the project with: this project's features, workers array and name
    freeFeatures(project->features);
    free(project->workers);
    free(project->name);
    free(project);
    //Remove this project from the company's project count
    (*projectCount)--;
}
//Organize the projects[] for continuity - remove the given project from the projects[] and replace it with the last
void organizeProjects(Project *projects[], Project *project, int projectCount){
    //Only this project is on projects[]
    if(projectCount == 1 && projects[FIRST_INDEX] == project){
        //Pointing the project in projects[] to NULL - removing it from the array
        projects[FIRST_INDEX] = NULL;
        return;
    }
    //Projects[] has more projects in it - find the given project
    for (int i = 0; i < projectCount; ++i) {
        //Match - the project found
        if(projects[i] == project){
            //Pointing the project in projects[] to the last project on the array
            //and pointing the last project in projects[] to NULL - (replacing them and removing the given project)
            projects[i] = projects[projectCount-ARRAY_INDEX];
            projects[projectCount-ARRAY_INDEX] = NULL;
            return;
        }
    }
}
//Organize the workers[] for continuity - remove the given worker from the workers[] and replace it with the last
void organizeWorkers(Worker *workers[],Worker *worker, int workerCount){
    //Only this worker is on workers[]
    if(workerCount == 1 && workers[FIRST_INDEX] == worker){
        //Pointing the worker in workers[] to NULL - removing it from the array
        workers[FIRST_INDEX] = NULL;
        return;
    }
    //Workers[] has more workers in it - find the given worker
    for (int i = 0; i < workerCount; ++i) {
        //Match - the worker found
        if(workers[i] == worker){
            //Pointing the worker in workers[] to the last worker on the array
            //and pointing the last worker in workers[] to NULL - (replacing them and removing the given worker)
            workers[i] = workers[workerCount-ARRAY_INDEX];
            workers[workerCount-ARRAY_INDEX] = NULL;
            return;
        }
    }
}
//Free worker from the company
void freeWorker(Worker *workers[],Worker *worker, int *workerCount, Project *projects[], int *projectCount){
    //Going through all the worker's projects
    for (int i = 0; i < worker->projectCount; ++i) {
        //This worker is the only worker on the project - remove this project also
        if(worker->projects[i]->workerCount == 1){
            //Organize the company's projects[] - remove this project from the array
            organizeProjects(projects,worker->projects[i],*projectCount);
            //Free this project
            freeProject(worker->projects[i], projectCount);
        }
        //There are more workers on the project
        else{
            //Organize this project's workers[] - remove the worker from the array
            organizeWorkers(worker->projects[i]->workers,worker,worker->projects[i]->workerCount);
            //Remove the worker from this project's worker count
            worker->projects[i]->workerCount--;
        }
    }
    //After removing the worker from all the projects he worked on
    //Organize the company's workers[] - remove this worker from the array
    organizeWorkers(workers,worker,*workerCount);
    //Free the worker with: the worker projects[] and name
    free(worker->projects);
    free(worker->name);
    free(worker);
    //Remove the worker from the company's worker count
    (*workerCount)--;
}
//Worker leaves the company - remove him
void leaveCompany(Worker *workers[], int *workerCount, Project *projects[], int *projectCount){
    if(*workerCount == 0){
        printf("There are no workers in the company yet, please join the company first.\n");
        return;
    }
    int workerNum;
    //Select the worker to leave the company from the list of workers
    printf("Select a worker to leave the company:\n");
    displayWorkers(workers,*workerCount);
    printf("Enter the worker's number: ");
    scanf("%d",&workerNum);
    if(workerNum > *workerCount || workerNum < LIST_FIRST_INDEX){
        printf("Invalid choice.\n");
        return;
    }
    //Call the freeWorker function with the selected worker and remove him from the company
    freeWorker(workers,workers[workerNum-ARRAY_INDEX], workerCount,projects, projectCount);
}
//Free all the company's projects and workers
void freeAllAllocations(Worker *workers[], int *workerCount, Project *projects[], int *projectCount){
    //Const variable for the workers count - the count decrease evey iteration of 'freeWorker'
    const int primeWorkerCount = *workerCount;
    //Going through all the workers in the company's workers[]
    for (int i = 0; i < primeWorkerCount; ++i) {
        //Free the worker from the company. Every iteration also organize the company's workers[] -
        //so the next worker will be in the first index of workers[]
        freeWorker(workers,workers[FIRST_INDEX],workerCount,projects,projectCount);
    }
    //Every project in the company projects[] left with no workers - freed.
    //All the workers in the company's workers[] freed -
    //so all the project in the company's projects[] freed as well
}
