int secondHighest(char* s) {
    int largest = -1;
    int secondLargest = -1;

    for (int i = 0; s[i] != '\0'; i++) {
        char current = s[i];

        if (current >= '0' && current <= '9') {
            int converted = current - '0';

            if (converted > largest) {
                secondLargest = largest;
                largest = converted;
            }
            else if (converted < largest &&
                     converted > secondLargest) {
                secondLargest = converted;
            }
        }
    }

    return secondLargest;
}

//**********************************
int secondHighest(char* s) {
    int retnum = -1;
    int len = strlen(s);
    for (int i = 0; i < len; i++)
    {
        int current = s[i];
        printf("%d\n",current);
        if((current > '0')&&(current < '9')) 
        {
            int converted = current - 48;
            if(converted > retnum) retnum = converted;
        }
    }
    return retnum;
}
//***********************************