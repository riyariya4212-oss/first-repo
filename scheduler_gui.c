#include <windows.h>
#include <stdio.h>
#include <string.h>

#define MAX 100

LRESULT CALLBACK WindowProcedure(HWND, UINT, WPARAM, LPARAM);

// ---------------- KAHN'S ALGORITHM ----------------
void kahn(char tasks[], int n, int graph[MAX][MAX], int in_degree[]) {

    int queue[MAX], front = 0, rear = 0;
    int result[MAX], index = 0;

    // Add nodes with in-degree 0
    for(int i = 0; i < n; i++) {
        if(in_degree[i] == 0) {
            queue[rear++] = i;
        }
    }

    while(front < rear) {
        int current = queue[front++];
        result[index++] = current;

        for(int i = 0; i < n; i++) {
            if(graph[current][i]) {
                in_degree[i]--;
                if(in_degree[i] == 0) {
                    queue[rear++] = i;
                }
            }
        }
    }

    char output[200] = "";

    if(index != n) {
        strcpy(output, "Cycle detected! No valid schedule.");
    } else {
        for(int i = 0; i < n; i++) {
            char temp[5];
            sprintf(temp, "%c ", tasks[result[i]]);
            strcat(output, temp);
        }
    }

    MessageBox(NULL, output, "Task Order", MB_OK);
}


// ---------------- GUI ----------------
LRESULT CALLBACK WindowProcedure(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {

    static HWND hTaskInput, hDepInput;

    switch(msg) {

        case WM_CREATE:

            CreateWindow("STATIC", "Tasks (A,B,C):",
                WS_VISIBLE | WS_CHILD,
                20, 20, 150, 20,
                hwnd, NULL, NULL, NULL);

            hTaskInput = CreateWindow("EDIT", "",
                WS_VISIBLE | WS_CHILD | WS_BORDER,
                180, 20, 200, 20,
                hwnd, NULL, NULL, NULL);

            CreateWindow("STATIC", "Dependencies (A-B,B-C):",
                WS_VISIBLE | WS_CHILD,
                20, 60, 200, 20,
                hwnd, NULL, NULL, NULL);

            hDepInput = CreateWindow("EDIT", "",
                WS_VISIBLE | WS_CHILD | WS_BORDER,
                220, 60, 200, 20,
                hwnd, NULL, NULL, NULL);

            CreateWindow("BUTTON", "Generate Schedule",
                WS_VISIBLE | WS_CHILD,
                150, 100, 180, 30,
                hwnd, (HMENU)1, NULL, NULL);

            break;

        case WM_COMMAND:
            if (LOWORD(wp) == 1) {

                char taskStr[100], depStr[100];
                GetWindowText(hTaskInput, taskStr, 100);
                GetWindowText(hDepInput, depStr, 100);

                char tasks[MAX];
                int n = 0;

                // Parse tasks
                for(int i = 0; taskStr[i] != '\0'; i++) {
                    if(taskStr[i] >= 'A' && taskStr[i] <= 'Z') {
                        tasks[n++] = taskStr[i];
                    }
                }

                int graph[MAX][MAX] = {0};
                int in_degree[MAX] = {0};

                // FIXED dependency parsing
                int i = 0;
                while(depStr[i] != '\0') {

                    if(depStr[i] >= 'A' && depStr[i] <= 'Z') {

                        char u = depStr[i];

                        i++;
                        while(depStr[i] != '\0' && !(depStr[i] >= 'A' && depStr[i] <= 'Z')) {
                            i++;
                        }

                        char v = depStr[i];

                        int ui = -1, vi = -1;

                        for(int j = 0; j < n; j++) {
                            if(tasks[j] == u) ui = j;
                            if(tasks[j] == v) vi = j;
                        }

                        if(ui != -1 && vi != -1) {
                            graph[ui][vi] = 1;
                            in_degree[vi]++;
                        }
                    }

                    i++;
                }

                kahn(tasks, n, graph, in_degree);
            }
            break;

        case WM_DESTROY:
            PostQuitMessage(0);
            break;
    }

    return DefWindowProc(hwnd, msg, wp, lp);
}


// ---------------- MAIN ----------------
int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR args, int ncmdshow) {

    WNDCLASS wc = {0};
    HWND hwnd;
    MSG msg;

    wc.lpfnWndProc = WindowProcedure;
    wc.hInstance = hInst;
    wc.lpszClassName = "MyWindowClass";

    RegisterClass(&wc);

    hwnd = CreateWindow(
        "MyWindowClass",
        "Task Scheduler (Kahn Algorithm)",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 500, 300,
        NULL, NULL, hInst, NULL
    );

    ShowWindow(hwnd, ncmdshow);

    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}