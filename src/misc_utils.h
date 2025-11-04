#ifndef MISC_UTILS_H 
#define MISC_UTILS_H 

static void xCopy(const char* data);
static void wCopy(const char* data);

#if defined(_WIN32) || defined(_WIN64)
    #include <Windows.h>
    #define copy wCopy
#elif defined(__linux__)
    #include <X11/Xlib.h>
    #include <X11/Xatom.h>
    #define copy xCopy
#endif

#include <stdbool.h>
#include <string.h>
#include <stdint.h>

static void xCopy(const char* data)
{
    Display* display = XOpenDisplay(NULL);
    Window window = 
        XCreateSimpleWindow(display, DefaultRootWindow(display), 0, 0, 128, 128, 0, 0, 0);
    
    char* supported_targets[2] = {"XA_STRING", "UTF8_STRING"};

    Atom clipboard = XInternAtom(display, "CLIPBOARD", False);
    Atom targets = XInternAtom(display, "TARGETS", False);
    Atom atom = XInternAtom(display, "XA_ATOM", False);

    Atom supported_targets_atoms[2];
    XInternAtoms(display, supported_targets, 2, False, supported_targets_atoms);

    XSetSelectionOwner(display, clipboard, window, CurrentTime);
    
    bool stop = false;
    
    while (!stop)
    {
        XEvent event;
        XNextEvent(display, &event);

        if (event.type == SelectionRequest)
        {
            XSelectionRequestEvent sre = event.xselectionrequest;
            
            if (XGetSelectionOwner(display, clipboard) == window && sre.selection == clipboard)
            {
                if (sre.property != None)
                {
                    if (sre.target == targets)
                    {
                        XChangeProperty(display, sre.requestor, sre.property, atom, 32, PropModeReplace, (unsigned char*)supported_targets_atoms, 2);
                    }
                    else if (sre.target == supported_targets_atoms[0] || sre.target == supported_targets_atoms[1])
                    {
                        XChangeProperty(display, sre.requestor, sre.property, sre.target, 8, PropModeReplace, (unsigned char*)data, strlen(data));
                        stop = true;
                    }

                    XSelectionEvent send_event = {
                        .type = SelectionNotify,
                        .serial = sre.serial,
                        .send_event = sre.send_event,
                        .display = sre.display,
                        .requestor = sre.requestor,
                        .selection = sre.selection,
                        .target = sre.target,
                        .property = sre.property,
                        .time = sre.time
                    };

                    XSendEvent(display, sre.requestor, 0, 0, (XEvent*)&send_event);
                }
            }
        }
    }
}

static void wCopy(const char* data)
{

}

#define OPTION_MARKER_INDEX 0
#define OPTION_INDEX 1

#define END 0
#define OK 1

typedef struct parser_t 
{
    //char* requires_arguments;
    char* option_argument;
    char option;

    uint8_t index;
} parser;

static int parseOptions(int argc, char** argv, parser* parser)
{    
    if (parser->index >= argc)
        return END;

    char* item = argv[parser->index];

    if (item[OPTION_MARKER_INDEX] == '-')
    {
        parser->option = item[OPTION_INDEX];
        parser->option_argument = NULL; 

        if (parser->index < argc - 1)
        {
            if (argv[parser->index + 1][OPTION_MARKER_INDEX] != '-')
            {
                parser->option_argument = argv[parser->index + 1];
                parser->index++;
            }
        }
    }
    else 
    {
        parser->option_argument = item;
    }

    parser->index++;
     
    return OK;
}

#endif // MISC_UTILS_H
