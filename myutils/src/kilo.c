#include <unistd.h>
#include <termios.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

struct termios orig_termios;

void disableRawMode()
{
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
}

void enableRawMode()
{
    tcgetattr(STDIN_FILENO, &orig_termios);
    atexit(disableRawMode);

    struct termios raw = orig_termios;
    raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);

    raw.c_oflag &= ~(OPOST);

    raw.c_cflag |= (CS8);

    raw.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);

    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 1;

    tcsetattr(STDERR_FILENO, TCSAFLUSH, &raw);
}

int main()
{
    enableRawMode();
    while(1){
        char ch = '\0';
        read(STDIN_FILENO, &c, 1);
        if(iscntrl(ch)){
            printf("%d\r\n", ch);
        }
        else{
            printf("%d (%c)\r\n", ch, ch);
        }
        if(c == 'q')break;
    }
    return 0;
}