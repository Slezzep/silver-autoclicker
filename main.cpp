//<<<<>>>>
//SilverKing
/**
        Agregar -lgdi32 al linker del compilador. ;)
        GCC 8.1.0
        -std=c++17
*/
//Definiciones para el estilos de windows

#define _WIN32_WINNT    0x0500
#define ISOLATION_AWARE_ENABLED 1

//Librerias

#include <windows.h>
#include <thread>
#include <mutex>
#include <cstdlib>
#include <stdlib.h>
#include <commctrl.h>
#include <unordered_map>

//Definiciones para el codigo

#define ID1 	    53
#define ID_CPS1     51
#define ID_RD1      12
#define ID_RD2      31
#define ID_RD3      32
#define ID_RD4      43
#define FKey        0x46

using namespace std;

//Objetos, clases y variables sumamente importantes

HWND boton;
HWND boton2;
HWND input;
HWND texto;
HWND cpsInput;
HWND hwnd;
HWND hotkey;
HWND radioBtn1;
HWND radioBtn2;
HWND radioBtn3;
HWND radioBtn4;
HWND ComboBox1;
mutex mtx;

bool bActivado = false;
bool bucle = true;
bool pararHilo = true;
bool alternado = false;
string bMensajes[2] = {"Presiona una\n tecla", "F"};
string bTxtMensaje = "F";
int x = 0, y = 0;
int tipoC = 0;
float valorCps = 12.00000;

SHORT keyz = 0x46;
DWORD tipodeClick1 = MOUSEEVENTF_LEFTDOWN;
DWORD tipodeClick2 = MOUSEEVENTF_LEFTUP;

//Teclas
std::string get_key_name_by_id( int id )
{
    static std::unordered_map <int, std::string> key_names =
    {
        { 0, "Vacio" },
        { VK_LBUTTON, "Mouse 1" },
        { VK_RBUTTON, "Mouse 2" },
        { VK_MBUTTON, "Mouse 3" },
        { VK_XBUTTON1, "Mouse 4" },
        { VK_XBUTTON2, "Mouse 5" },
        { VK_BACK, "Back" },
        { VK_TAB, "Tab" },
        { VK_CLEAR, "Clear" },
        { VK_RETURN, "Enter" },
        { VK_SHIFT, "Shift" },
        { VK_CONTROL, "Ctrl" },
        { VK_MENU, "Alt" },
        { VK_PAUSE, "Pause" },
        { VK_CAPITAL, "Caps Lock" },
        { VK_ESCAPE, "Escape" },
        { VK_SPACE, "Space" },
        { VK_PRIOR, "Page Up" },
        { VK_NEXT, "Page Down" },
        { VK_END, "End" },
        { VK_HOME, "Home" },
        { VK_LEFT, "Left Key" },
        { VK_UP, "Up Key" },
        { VK_RIGHT, "Right Key" },
        { VK_DOWN, "Down Key" },
        { VK_SELECT, "Select" },
        { VK_PRINT, "Print Screen" },
        { VK_INSERT, "Insert" },
        { VK_DELETE, "Delete" },
        { VK_HELP, "Help" },
        { VK_SLEEP, "Sleep" },
        { VK_MULTIPLY, "*" },
        { VK_ADD, "+" },
        { VK_SUBTRACT, "-" },
        { VK_DECIMAL, "." },
        { VK_DIVIDE, "/" },
        { VK_NUMLOCK, "Num Lock" },
        { VK_SCROLL, "Scroll" },
        { VK_LSHIFT, "Left Shift" },
        { VK_RSHIFT, "Right Shift" },
        { VK_LCONTROL, "Left Ctrl" },
        { VK_RCONTROL, "Right Ctrl" },
        { VK_LMENU, "Left Alt" },
        { VK_RMENU, "Right Alt" },
    };

    if (id >= 0x30 && id <= 0x5A)
    {
        return std::string( 1, (char) id );
    }
    if (id >= 0x60 && id <= 0x69)
    {
        return "Num " + std::to_string( id - 0x60 );
    }
    if (id >= 0x70 && id <= 0x87)
    {
        return "F" + std::to_string( ( id - 0x70 ) + 1 );
    }
    return key_names[id];
}

int GetKey()
{
    int asciiCode = 0x0;
    if(bActivado)
    {
        for(int i = 1; i < 256; i++){
            if(GetAsyncKeyState(i) == -32767 && GetAsyncKeyState(i) & 0x8000){
                if(i != 12){
                    asciiCode = i == VK_ESCAPE ? 0 : (char) i;
                    bActivado = false;
                    bMensajes[1] = get_key_name_by_id(asciiCode);
                    SetWindowText(boton, bTxtMensaje.c_str());
                    break;
                } else if(i == 12){
                    MessageBoxEx(NULL, (""), (""), MB_ICONEXCLAMATION, NULL);
                }
            }
        }
    } else if ( !bActivado){
        bMensajes[0] = "Presiona una tecla";
    } else {
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }
    return asciiCode;
}
//Funcion del autoclick

void fAutoClick(){
    char clickps[10];
    bool pressd = false;

    //Prioridad del hilo

    SetThreadPriority((HANDLE) std::this_thread::get_id, THREAD_PRIORITY_TIME_CRITICAL);
    //Bucle

    while(bucle){
        if(bActivado){
            keyz = GetKey();
            bTxtMensaje = bMensajes[0];
        } else {
            bTxtMensaje = bMensajes[1];
            std::this_thread::sleep_for(1ms);
        }
        switch(tipoC){
            case 0:{
                float calculoCps = 1000.000000000 / valorCps;
                GetDlgItemText(hwnd, ID_CPS1, clickps, 4);
                valorCps = atof(clickps);

                if(GetAsyncKeyState(keyz) & 0x8000){
                    Sleep(calculoCps);
                    POINT pos;
                    GetCursorPos(&pos);
                    x = pos.x;
                    y = pos.y;
                    mouse_event(tipodeClick1, x, y, 0, 0);
                    mouse_event(tipodeClick2, x, y, 0, 0);
                } else if (!GetAsyncKeyState(keyz)){
                    std::this_thread::sleep_for(1ms);
                }
                break;
            }
            case 1:{
                if(GetAsyncKeyState(keyz) & 0x8000){
                    pressd = true;
                }
                if(pressd && !(GetAsyncKeyState(keyz) & 0x8000)){
                    alternado = !alternado;
                    pressd = false;
                }


                if(alternado){
                    float calculoCps = 1000.0 / valorCps;
                    Sleep(calculoCps);
                    POINT pos;
                    GetCursorPos(&pos);
                    x = pos.x;
                    y = pos.y;
                    mouse_event(tipodeClick1, x, y, 0, 0);
                    mouse_event(tipodeClick2, x, y, 0, 0);
                } else {
                    std::this_thread::sleep_for(1ms);
                }


                break;
            }

        }

        SetWindowText(boton, bTxtMensaje.c_str());
    }

    mtx.unlock();
}

//Callback de la ventana
LRESULT CALLBACK WndProc(HWND hwnd, UINT Message, WPARAM wParam, LPARAM lParam)
{
    switch(Message){
    //Cuando la ventana sea cerrada
    case WM_DESTROY:{
        bucle = false;
        pararHilo = false;
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        if(!bucle)
        {
            std::exit(0);
            DestroyWindow(hwnd);
            return 0;
        }
        PostQuitMessage(0);
        break;
    }
    //Cuando la ventana sea creada
    case WM_CREATE:{
        boton = CreateWindowEx(0, "button", (bTxtMensaje.c_str()), WS_VISIBLE | WS_CHILD, 30, 25, 80, 60, hwnd, (HMENU)ID1, GetModuleHandle(NULL), 0);
        texto = CreateWindowEx(0, "static", ("Tecla:"), WS_VISIBLE | WS_CHILD, 30, 5, 50, 20, hwnd, NULL, GetModuleHandle(NULL), 0);
        cpsInput = CreateWindowEx(0, "edit", ("12"), WS_VISIBLE | WS_CHILD | ES_NUMBER | WS_BORDER, 30, 110, 80, 20, hwnd, (HMENU)ID_CPS1, NULL, 0);
        radioBtn1 = CreateWindowEx(0, "button", ("Mantener"), WS_VISIBLE | WS_CHILD | BS_AUTORADIOBUTTON | WS_GROUP, 30, 340, 80, 20, hwnd, (HMENU) ID_RD3, NULL, 0);
        radioBtn2 = CreateWindowEx(0, "button", ("Alternar"), WS_VISIBLE | WS_CHILD | BS_AUTORADIOBUTTON, 30, 360, 80, 20, hwnd, (HMENU) ID_RD4, NULL, 0);
        radioBtn3 = CreateWindowEx(0, "button", ("Mouse 1"), WS_VISIBLE | WS_CHILD | BS_AUTORADIOBUTTON | WS_GROUP, 30, 250, 80, 20, hwnd, (HMENU) ID_RD1, NULL, 0);
        radioBtn4 = CreateWindowEx(0, "button", ("Mouse 2"), WS_VISIBLE | WS_CHILD | BS_AUTORADIOBUTTON, 30, 270, 80, 20, hwnd, (HMENU) ID_RD2, NULL, 0);

        SendMessage(radioBtn1, BM_SETCHECK, BST_CHECKED, 1);
        SendMessage(radioBtn3, BM_SETCHECK, BST_CHECKED, 1);

        break;
    }
    //Colores
    case WM_CTLCOLORSTATIC:{
        HDC hdc = (HDC) wParam;
        SetTextColor(hdc, RGB(0, 0, 0));
        SetBkColor(hdc, RGB(255, 255, 255));
        return (INT_PTR)CreateSolidBrush(RGB(255, 255, 255));
        break;
    }
    //Eventos
    case WM_COMMAND:{
        switch(LOWORD(wParam)){
        //Si el boton ha sido presionado, ID1
        case ID1:
            if(!bActivado)
            {
                keyz = GetKey();
                bTxtMensaje = bMensajes[1];
                bActivado = true;
            }
            SetWindowText(boton, bTxtMensaje.c_str());
            break;
        case ID_RD1:
            tipodeClick1 = MOUSEEVENTF_LEFTDOWN;
            tipodeClick2 = MOUSEEVENTF_LEFTUP;
            break;
        case ID_RD2:
            tipodeClick1 = MOUSEEVENTF_RIGHTDOWN;
            tipodeClick2 = MOUSEEVENTF_RIGHTUP;
            break;
        case ID_RD3:
            tipoC = 0;
            break;
        case ID_RD4:
            tipoC = 1;
            break;
        }
        break;
    }

    default:
        return DefWindowProc(hwnd, Message, wParam, lParam);
    }
    return 0;
}

//Creacion y configuracion de la ventana

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    WNDCLASSEX wc;
    //HWND hwnd;

    MSG msg;

    memset(&wc,0,sizeof(wc));
    wc.cbSize		 = sizeof(WNDCLASSEX);
    wc.lpfnWndProc	 = WndProc;
    wc.hInstance	 = hInstance;
    wc.hCursor		 = LoadCursor(NULL, IDC_ARROW);

    wc.hbrBackground = CreateSolidBrush(RGB(255,255,255));
    wc.lpszClassName = "WindowClass";
    wc.hIcon		 = LoadIcon(NULL, IDI_APPLICATION);
    wc.hIconSm		 = LoadIcon(NULL, IDI_APPLICATION);

    if(!RegisterClassEx(&wc))
    {
        MessageBox(NULL, "Error de Registracion fallida!","Error!",MB_ICONEXCLAMATION|MB_OK);
        return 0;
    }

    SetPriorityClass(GetCurrentProcess(), REALTIME_PRIORITY_CLASS);

    //Establecer los hilos (No borrar, es necesario el multiproceso)
    std::thread(fAutoClick).detach();
    mtx.lock();

    hwnd = CreateWindowEx(WS_EX_CLIENTEDGE,"WindowClass","SilverAC",WS_VISIBLE | WS_CAPTION | WS_MINIMIZEBOX | WS_POPUPWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 150, 440,NULL,NULL,hInstance,NULL);

    ShowWindow(hwnd, nCmdShow);
    ShowWindow(GetConsoleWindow(), SW_HIDE);
    FreeConsole();

    if(hwnd == NULL)
    {
        MessageBox(NULL, "Ha ocurrido un error desconocido.", "Error al ejecutar el programa!",MB_ICONEXCLAMATION|MB_OK);
        return 0;
    }

    while(GetMessage(&msg, NULL, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return msg.wParam;
}
