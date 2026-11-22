bool checkString(char* s) {
    int len = strlen(s);
    int nope = -1;
    for(int i = 0; i < len; i++)
    {
        if((s[i] == 98)&&(nope == -1)) nope = 0;
        if((s[i] == 97)&&(nope == 0)) return false;
//        printf("%d\n",s[i]);
    }
    return true;
}