int minLights(int* lights, int lightsSize) {
    int n = lightsSize;
    int* ends = calloc(n, sizeof(int));

    if (ends == NULL)
        return -1;

    for (int i = 0; i < n; i++) {
        if (lights[i] == 0)
            continue;

        int left = i - lights[i];
        int right = i + lights[i] + 1;

        if (left < 0)
            left = 0;
        if (right > n)
            right = n;

        if (right > ends[left])
            ends[left] = right;
    }

    int answer = 0;
    int reach = 0;

    for (int i = 0; i < n; i++) {
        if (ends[i] > reach)
            reach = ends[i];

        if (i >= reach) {
            answer++;
            reach = i + 3;

            if (reach > n)
                reach = n;
        }
    }

    free(ends);
    return answer;
}