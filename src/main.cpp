#define _WIN32_IE 0x0300
#include <windows.h>
#include <commctrl.h>
#include <string>
#include <vector>
#include <cstdio>
#include "EnergyManager.h"

EnergyManager g_Manager;

#define IDC_DATE_EDIT 101
#define IDC_KWH_EDIT 102
#define IDC_ADD_BTN 103
#define IDC_STATS_LABEL 104
#define IDC_REPORT_LIST 105
#define IDC_GRAPH_AREA 106

HWND hDateEdit, hKwhEdit, hAddBtn, hStatsLabel, hReportList;
bool g_DarkMode = false; 

const COLORREF DARK_BG = RGB(32, 33, 36);
const COLORREF DARK_FG = RGB(232, 234, 237);
const COLORREF DARK_INPUT = RGB(48, 49, 52);
const COLORREF ACCENT_COLOR = RGB(100, 149, 237);

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

void UpdateStats(HWND hWnd) {
    const EnergyRecord* min = g_Manager.GetMinConsumption();
    const EnergyRecord* max = g_Manager.GetMaxConsumption();
    double totalCost = g_Manager.CalculateTotalCost();
    double median = g_Manager.GetMedian();
    
    std::string text = "Resumen:\r\n";
    text += "Min: " + (min ? std::to_string(min->consumptionKWh) : "0.0") + " kWh\r\n";
    text += "Max: " + (max ? std::to_string(max->consumptionKWh) : "0.0") + " kWh\r\n";
    text += "Mediana: " + std::to_string(median) + " kWh\r\n";
    text += "Costo Total: $" + std::to_string(totalCost);
    
    SetWindowText(hStatsLabel, text.c_str());
    
    RECT rc;
    GetClientRect(hWnd, &rc);
    rc.top = 250; 
    InvalidateRect(hWnd, &rc, TRUE);
    
    SendMessage(hReportList, LB_RESETCONTENT, 0, 0);
    
    std::vector<EnergyRecord> sorted = g_Manager.GetSortedRecords(false);
    
    SendMessage(hReportList, LB_ADDSTRING, 0, (LPARAM)"--- RANKING (Heapsort) ---");
    
    for(const auto& r : sorted) {
        std::string line = r.dateStr + " : " + std::to_string(r.consumptionKWh) + " kWh";
        SendMessage(hReportList, LB_ADDSTRING, 0, (LPARAM)line.c_str());
    }
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    if (strlen(lpCmdLine) > 0) {
        std::string cmd = lpCmdLine;
        if (cmd.find("-backup") != std::string::npos) {
            CopyFile("data.txt", "backup_data.txt", FALSE);
            MessageBox(NULL, "Respaldo completado (backup_data.txt)", "CLI Tool", MB_OK);
            return 0;
        }
    }

    g_DarkMode = true;

    WNDCLASSEX wc = {0};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(g_DarkMode ? CreateSolidBrush(DARK_BG) : (HBRUSH)(COLOR_WINDOW + 1));
    wc.lpszClassName = "EnergiaAppClass";
    
    RegisterClassEx(&wc);

    HWND hWnd = CreateWindowEx(0, "EnergiaAppClass", "Monitor Consumo Energetico", 
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT, 800, 600, 
        NULL, NULL, hInstance, NULL);

    MSG msg;
    while(GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return msg.wParam;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    static HBRUSH hBrushDark = CreateSolidBrush(DARK_BG);
    static HBRUSH hBrushInput = CreateSolidBrush(DARK_INPUT);

    switch(msg) {
        case WM_CREATE: {
            CreateWindow("STATIC", "Fecha (YYYY-MM-DD):", WS_VISIBLE | WS_CHILD, 20, 20, 150, 20, hWnd, NULL, NULL, NULL);
            hDateEdit = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER, 20, 45, 150, 25, hWnd, (HMENU)IDC_DATE_EDIT, NULL, NULL);
            
            CreateWindow("STATIC", "Consumo (kWh):", WS_VISIBLE | WS_CHILD, 200, 20, 150, 20, hWnd, NULL, NULL, NULL);
            hKwhEdit = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER, 200, 45, 150, 25, hWnd, (HMENU)IDC_KWH_EDIT, NULL, NULL);
            
            hAddBtn = CreateWindow("BUTTON", "Registrar", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON, 380, 45, 100, 25, hWnd, (HMENU)IDC_ADD_BTN, NULL, NULL);
            
            hStatsLabel = CreateWindow("STATIC", "Estadisticas...", WS_VISIBLE | WS_CHILD, 20, 90, 460, 60, hWnd, (HMENU)IDC_STATS_LABEL, NULL, NULL);
            
            hReportList = CreateWindow("LISTBOX", "", WS_VISIBLE | WS_CHILD | WS_BORDER | WS_VSCROLL | LBS_NOTIFY, 500, 20, 250, 200, hWnd, (HMENU)IDC_REPORT_LIST, NULL, NULL);

            UpdateStats(hWnd);
            break;
        }
        case WM_CTLCOLORSTATIC: {
            if (g_DarkMode) {
                HDC hdc = (HDC)wParam;
                SetTextColor(hdc, DARK_FG);
                SetBkColor(hdc, DARK_BG);
                return (LRESULT)hBrushDark;
            }
            break;
        }
        case WM_CTLCOLOREDIT: 
        case WM_CTLCOLORLISTBOX: {
            if (g_DarkMode) {
                HDC hdc = (HDC)wParam;
                SetTextColor(hdc, DARK_FG);
                SetBkColor(hdc, DARK_INPUT);
                return (LRESULT)hBrushInput;
            }
            break;
        }
        case WM_COMMAND: {
            if (LOWORD(wParam) == IDC_ADD_BTN) {
                char dateBuf[64], kwhBuf[64];
                GetWindowText(hDateEdit, dateBuf, 64);
                GetWindowText(hKwhEdit, kwhBuf, 64);
                
                double kwh = 0.0;
                try {
                    kwh = std::stod(kwhBuf);
                } catch(...) {
                    MessageBox(hWnd, "Valor de consumo invalido", "Error", MB_ICONERROR);
                    break;
                }
                
                if (g_Manager.IsExcessive(kwh)) {
                     MessageBox(hWnd, "ALERTA DINAMICA: Consumo Inusual detectado (Supera umbral dinamico o > 500)", "Alerta de Consumo", MB_OK | MB_ICONWARNING);
                }

                if (g_Manager.AddRecord(dateBuf, kwh)) {
                    MessageBox(hWnd, "Registro Agregado", "Exito", MB_OK);
                    UpdateStats(hWnd);
                    SetWindowText(hDateEdit, "");
                    SetWindowText(hKwhEdit, "");
                } else {
                    MessageBox(hWnd, "Error al agregar. Verifique formato fecha YYYY-MM-DD", "Error", MB_OK);
                }
            }
            break;
        }
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            
            RECT rc;
            GetClientRect(hWnd, &rc);
            int graphTop = 250;
            int marginLeft = 50;
            int marginBottom = 30;
            int graphHeight = rc.bottom - graphTop - marginBottom - 10;
            int graphWidth = rc.right - marginLeft - 20;
            
            if (graphHeight > 0 && graphWidth > 0) {
                HBRUSH bgBrush = CreateSolidBrush(g_DarkMode ? RGB(40,40,40) : RGB(240,240,240));
                RECT graphRect = {marginLeft, graphTop, marginLeft + graphWidth, graphTop + graphHeight};
                FillRect(hdc, &graphRect, bgBrush);
                DeleteObject(bgBrush);
                
                HPEN pen = CreatePen(PS_SOLID, 2, g_DarkMode ? DARK_FG : RGB(0,0,0));
                SelectObject(hdc, pen);
                
                MoveToEx(hdc, marginLeft, graphTop + graphHeight, NULL);
                LineTo(hdc, marginLeft + graphWidth, graphTop + graphHeight);
                
                MoveToEx(hdc, marginLeft, graphTop + graphHeight, NULL);
                LineTo(hdc, marginLeft, graphTop);
                
                SetBkMode(hdc, TRANSPARENT);
                SetTextColor(hdc, g_DarkMode ? DARK_FG : RGB(0,0,0));

                std::vector<EnergyRecord> recs = g_Manager.GetAllRecords();
                std::sort(recs.begin(), recs.end(), EnergyRecord::CompareByDate);
                
                if (!recs.empty()) {
                    double maxVal = 0;
                    for(auto& r : recs) if(r.consumptionKWh > maxVal) maxVal = r.consumptionKWh;
                    if(maxVal < 1) maxVal = 1;

                    char buf[32];
                    snprintf(buf, 32, "%.0f", maxVal);
                    TextOut(hdc, 5, graphTop, buf, strlen(buf));
                    
                    snprintf(buf, 32, "%.0f", maxVal/2);
                    TextOut(hdc, 5, graphTop + graphHeight/2 - 8, buf, strlen(buf));
                    
                    TextOut(hdc, 5, graphTop + graphHeight - 15, "0", 1);

                    HPEN linePen = CreatePen(PS_SOLID, 2, ACCENT_COLOR);
                    SelectObject(hdc, linePen);
                    
                    int count = recs.size();
                    int step = (count > 1) ? graphWidth / (count - 1) : graphWidth/2;
                    
                    for(int i=0; i<count; i++) {
                        int x = marginLeft + i * step;
                        if (x > marginLeft + graphWidth) x = marginLeft + graphWidth;

                        int y = (graphTop + graphHeight) - (int)((recs[i].consumptionKWh / maxVal) * graphHeight);
                        
                        if (i==0) MoveToEx(hdc, x, y, NULL);
                        else LineTo(hdc, x, y);
                        
                        Ellipse(hdc, x-3, y-3, x+3, y+3);

                        if (i == 0 || i == count - 1 || (count > 10 && i % 5 == 0)) {
                             std::string dStr = recs[i].dateStr.substr(5); 
                             TextOut(hdc, x - 15, graphTop + graphHeight + 5, dStr.c_str(), dStr.length());
                        }
                    }
                    DeleteObject(linePen);
                }
                DeleteObject(pen);
            }

            EndPaint(hWnd, &ps);
            break;
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            break;
        default:
            return DefWindowProc(hWnd, msg, wParam, lParam);
    }
    return 0;
}
