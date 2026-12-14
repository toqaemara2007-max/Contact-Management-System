#include <windows.h>
#include <commctrl.h>
#include <string>
#include <vector>
#include <functional>
using namespace std;

// Contact Management System - modernized Win32 GUI
struct Contact { string id, name, phone; };
struct Node { Contact data; Node* next; Node(const Contact& c):data(c),next(nullptr){} };
class HashTable {
    struct Entry { string key; Node* value; Entry* next; Entry(const string& k,Node* v):key(k),value(v),next(nullptr){} };
    static const int SIZE=101; vector<Entry*> buckets;
    int idx(const string& s) const { return (int)(hash<string>{}(s)%SIZE); }
public:
    HashTable():buckets(SIZE,nullptr){}
    Node* find(const string& k) const { for(Entry* e=buckets[idx(k)];e;e=e->next) if(e->key==k)return e->value; return nullptr; }
    void put(const string& k,Node* v){int i=idx(k);Entry* e=new Entry(k,v);e->next=buckets[i];buckets[i]=e;}
    void erase(const string& k){int i=idx(k);Entry *p=nullptr,*e=buckets[i];while(e){if(e->key==k){if(p)p->next=e->next;else buckets[i]=e->next;delete e;return;}p=e;e=e->next;}}
    ~HashTable(){for(auto e:buckets)while(e){Entry*t=e;e=e->next;delete t;}}
};
class ContactManager {
    Node* head; HashTable byId,byPhone;
public:
    ContactManager():head(nullptr){}
    ~ContactManager(){while(head){Node*t=head;head=head->next;delete t;}}
    bool add(const Contact& c){if(c.id.empty()||c.name.empty()||c.phone.empty()||byId.find(c.id)||byPhone.find(c.phone))return false;Node*n=new Node(c);if(!head)head=n;else{Node*p=head;while(p->next)p=p->next;p->next=n;}byId.put(c.id,n);byPhone.put(c.phone,n);return true;}
    Node* searchId(const string& id){return byId.find(id);} Node* searchPhone(const string& p){return byPhone.find(p);}
    bool update(const string& id,const string& name,const string& phone){Node*n=byId.find(id);if(!n||name.empty()||phone.empty())return false;Node*owner=byPhone.find(phone);if(owner&&owner!=n)return false;byPhone.erase(n->data.phone);n->data.name=name;n->data.phone=phone;byPhone.put(phone,n);return true;}
    bool remove(const string& id){Node*p=nullptr,*n=head;while(n&&n->data.id!=id){p=n;n=n->next;}if(!n)return false;if(p)p->next=n->next;else head=n->next;byId.erase(n->data.id);byPhone.erase(n->data.phone);delete n;return true;}
    vector<Contact> all() const {vector<Contact> v;for(Node*n=head;n;n=n->next)v.push_back(n->data);return v;}
};

static const COLORREF NAVY=RGB(22,38,68), BLUE=RGB(43,105,190), BG=RGB(241,245,251), WHITE=RGB(255,255,255), TEXT=RGB(35,48,68), MUTED=RGB(103,119,141), GREEN=RGB(35,145,108), RED=RGB(190,65,75);
ContactManager manager; HWND hId,hName,hPhone,hList,hStatus,hMain; HINSTANCE gInst;
HFONT fTitle,fLabel,fInput,fButton,fSmall; HBRUSH bgBrush,whiteBrush,navyBrush;
string getText(HWND h){int len=GetWindowTextLengthA(h);string s(len+1,'\0');GetWindowTextA(h,&s[0],len+1);s.resize(len);return s;}
void setStatus(const string&s){SetWindowTextA(hStatus,s.c_str());}
void applyFont(HWND h,HFONT f){SendMessageA(h,WM_SETFONT,(WPARAM)f,TRUE);}
void refresh(){SendMessageA(hList,LB_RESETCONTENT,0,0);for(const auto&c:manager.all()){string row="  "+c.id+"     |     "+c.name+"     |     "+c.phone;SendMessageA(hList,LB_ADDSTRING,0,(LPARAM)row.c_str());}}
void clearFields(){SetWindowTextA(hId,"");SetWindowTextA(hName,"");SetWindowTextA(hPhone,"");SetFocus(hId);}
HWND label(HWND p,const char*t,int x,int y,int w,int h,HFONT f=fLabel){HWND z=CreateWindowA("STATIC",t,WS_CHILD|WS_VISIBLE,x,y,w,h,p,nullptr,gInst,nullptr);applyFont(z,f);return z;}
HWND input(HWND p,int id,int x,int y,int w){HWND z=CreateWindowA("EDIT","",WS_CHILD|WS_VISIBLE|WS_BORDER|ES_AUTOHSCROLL,x,y,w,34,p,(HMENU)(INT_PTR)id,gInst,nullptr);applyFont(z,fInput);return z;}
HWND button(HWND p,const char*t,int id,int x,int y,int w,COLORREF color){HWND z=CreateWindowA("BUTTON",t,WS_CHILD|WS_VISIBLE|BS_OWNERDRAW,x,y,w,38,p,(HMENU)(INT_PTR)id,gInst,nullptr);SetPropA(z,"btnColor",(HANDLE)(ULONG_PTR)color);applyFont(z,fButton);return z;}
LRESULT CALLBACK WndProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
 if(msg==WM_CREATE){
  hMain=hwnd;
  fTitle=CreateFontA(25,0,0,0,FW_BOLD,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_SWISS,"Segoe UI");
  fLabel=CreateFontA(15,0,0,0,FW_SEMIBOLD,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_SWISS,"Segoe UI");
  fInput=CreateFontA(16,0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_SWISS,"Segoe UI");
  fButton=CreateFontA(14,0,0,0,FW_SEMIBOLD,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_SWISS,"Segoe UI");
  fSmall=CreateFontA(12,0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_SWISS,"Segoe UI");
  bgBrush=CreateSolidBrush(BG);whiteBrush=CreateSolidBrush(WHITE);navyBrush=CreateSolidBrush(NAVY);
  label(hwnd,"CONTACT MANAGEMENT",28,20,450,36,fTitle);
  label(hwnd,"Manage your contacts in one place",30,57,450,24,fSmall);
  // Input card
  label(hwnd,"CONTACT DETAILS",30,105,300,24);
  label(hwnd,"CONTACT ID",30,140,150,20,fSmall); hId=input(hwnd,101,30,162,205);
  label(hwnd,"FULL NAME",260,140,150,20,fSmall); hName=input(hwnd,102,260,162,225);
  label(hwnd,"PHONE NUMBER",510,140,150,20,fSmall); hPhone=input(hwnd,103,510,162,205);
  button(hwnd,"+  Add Contact",1,30,220,145,BLUE);
  button(hwnd,"Search by ID",2,185,220,125,NAVY);
  button(hwnd,"Search by Phone",3,320,220,145,NAVY);
  button(hwnd,"Update",4,475,220,105,GREEN);
  button(hwnd,"Delete",5,590,220,105,RED);
  button(hwnd,"Clear",6,705,220,80,RGB(112,126,146));
  label(hwnd,"YOUR CONTACTS",30,285,300,24);
  hList=CreateWindowA("LISTBOX","",WS_CHILD|WS_VISIBLE|WS_BORDER|WS_VSCROLL|LBS_NOTIFY|LBS_NOINTEGRALHEIGHT,30,315,755,290,hwnd,(HMENU)104,gInst,nullptr);applyFont(hList,fInput);
  hStatus=CreateWindowA("STATIC","Ready  |  Enter contact details, then choose an action.",WS_CHILD|WS_VISIBLE,30,620,755,28,hwnd,(HMENU)105,gInst,nullptr);applyFont(hStatus,fLabel);
  return 0;
 }
 if(msg==WM_CTLCOLORSTATIC){HDC dc=(HDC)wp;HWND ctl=(HWND)lp;SetBkMode(dc,TRANSPARENT);if(ctl==hStatus){SetTextColor(dc,BLUE);return (LRESULT)bgBrush;}SetTextColor(dc,TEXT);return (LRESULT)bgBrush;}
 if(msg==WM_CTLCOLOREDIT||msg==WM_CTLCOLORLISTBOX){HDC dc=(HDC)wp;SetTextColor(dc,TEXT);SetBkColor(dc,WHITE);return (LRESULT)whiteBrush;}
 if(msg==WM_ERASEBKGND){RECT r;GetClientRect(hwnd,&r);FillRect((HDC)wp,&r,bgBrush);return 1;}
 if(msg==WM_DRAWITEM){DRAWITEMSTRUCT* d=(DRAWITEMSTRUCT*)lp;if(d->CtlType==ODT_BUTTON){COLORREF c=(COLORREF)(ULONG_PTR)GetPropA(d->hwndItem,"btnColor");HBRUSH b=CreateSolidBrush(c);FillRect(d->hDC,&d->rcItem,b);DeleteObject(b);SetBkMode(d->hDC,TRANSPARENT);SetTextColor(d->hDC,WHITE);char text[128];GetWindowTextA(d->hwndItem,text,sizeof(text));DrawTextA(d->hDC,text,-1,&d->rcItem,DT_CENTER|DT_VCENTER|DT_SINGLELINE);if(d->itemState&ODS_FOCUS){FrameRect(d->hDC,&d->rcItem,(HBRUSH)GetStockObject(WHITE_BRUSH));}return TRUE;}}
 if(msg==WM_COMMAND){string id=getText(hId),name=getText(hName),phone=getText(hPhone);switch(LOWORD(wp)){
  case 1: if(manager.add({id,name,phone})){refresh();setStatus("Contact added successfully.");clearFields();}else setStatus("Add failed: fill all fields and use a unique ID and phone.");break;
  case 2:{Node*n=manager.searchId(id);if(n){SetWindowTextA(hName,n->data.name.c_str());SetWindowTextA(hPhone,n->data.phone.c_str());setStatus("Contact found by ID.");}else setStatus("Contact not found.");break;}
  case 3:{Node*n=manager.searchPhone(phone);if(n){SetWindowTextA(hId,n->data.id.c_str());SetWindowTextA(hName,n->data.name.c_str());setStatus("Contact found by phone.");}else setStatus("Contact not found.");break;}
  case 4: if(manager.update(id,name,phone)){refresh();setStatus("Contact updated successfully.");}else setStatus("Update failed: check ID, fields, and unique phone.");break;
  case 5: if(manager.remove(id)){refresh();setStatus("Contact deleted successfully.");clearFields();}else setStatus("Delete failed: ID not found.");break;
  case 6: clearFields();setStatus("Fields cleared.");break;
  case 104: if(HIWORD(wp)==LBN_SELCHANGE){int i=(int)SendMessageA(hList,LB_GETCURSEL,0,0);if(i!=LB_ERR){auto v=manager.all();if(i<(int)v.size()){SetWindowTextA(hId,v[i].id.c_str());SetWindowTextA(hName,v[i].name.c_str());SetWindowTextA(hPhone,v[i].phone.c_str());}}}break;
 }return 0;}
 if(msg==WM_DESTROY){DeleteObject(fTitle);DeleteObject(fLabel);DeleteObject(fInput);DeleteObject(fButton);DeleteObject(fSmall);DeleteObject(bgBrush);DeleteObject(whiteBrush);DeleteObject(navyBrush);PostQuitMessage(0);return 0;}
 return DefWindowProcA(hwnd,msg,wp,lp);
}
int WINAPI WinMain(HINSTANCE hInstance,HINSTANCE,LPSTR,int nCmdShow){gInst=hInstance;INITCOMMONCONTROLSEX ic={sizeof(ic),ICC_STANDARD_CLASSES};InitCommonControlsEx(&ic);WNDCLASSA wc={};wc.lpfnWndProc=WndProc;wc.hInstance=hInstance;wc.lpszClassName="ContactManagerModernWindow";wc.hCursor=LoadCursor(nullptr,IDC_ARROW);wc.hbrBackground=(HBRUSH)(COLOR_WINDOW+1);wc.hIcon=LoadIcon(nullptr,IDI_APPLICATION);if(!RegisterClassA(&wc))return 0;HWND hwnd=CreateWindowA(wc.lpszClassName,"Contact Management System",WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX|WS_VISIBLE,CW_USEDEFAULT,CW_USEDEFAULT,835,710,nullptr,nullptr,hInstance,nullptr);if(!hwnd)return 0;ShowWindow(hwnd,nCmdShow);UpdateWindow(hwnd);MSG msg;while(GetMessageA(&msg,nullptr,0,0)>0){TranslateMessage(&msg);DispatchMessageA(&msg);}return (int)msg.wParam;}
