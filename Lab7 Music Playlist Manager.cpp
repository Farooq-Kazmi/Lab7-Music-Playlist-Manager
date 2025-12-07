#include <iostream>
using namespace std;

// Normal Playlist
struct Track{
    int ID;
    string Name,Artist;
    float Duration;
    Track *Next=0;
};

Track *HeadNormal=0;

// Premium Playlist
struct PTrack{
    int ID;
    string Title,Artist,Album;
    float Duration;
    PTrack *Next=0;
    PTrack *Prev=0;
};

PTrack *HeadPremium=0;

// NORMAL – Insert Beginning
void beg_normal(int id,string n,string a,float d){
    Track *t=new Track;
    t->ID=id; t->Name=n; t->Artist=a; t->Duration=d;

    if(HeadNormal==0){
        HeadNormal=t;
        t->Next=t;
    }
    else{
        Track *temp=HeadNormal;
        while(temp->Next!=HeadNormal)
            temp=temp->Next;
        t->Next=HeadNormal;
        HeadNormal=t;
        temp->Next=HeadNormal;
    }
}

// NORMAL – Insert End
void end_normal(int id,string n,string a,float d){
    Track *t=new Track;
    t->ID=id; t->Name=n; t->Artist=a; t->Duration=d;

    if(HeadNormal==0){
        HeadNormal=t;
        t->Next=t;
    }
    else{
        Track *temp=HeadNormal;
        while(temp->Next!=HeadNormal)
            temp=temp->Next;
        temp->Next=t;
        t->Next=HeadNormal;
    }
}

// NORMAL – Insert at Position
void ind_normal(int id,string n,string a,float d,int pos){
    if(pos==1){
        beg_normal(id,n,a,d);
        return;
    }

    Track *t=new Track;
    t->ID=id; t->Name=n; t->Artist=a; t->Duration=d;

    Track *temp=HeadNormal;
    bool ok=true;

    for(int i=2;i<pos;i++){
        if(temp->Next!=HeadNormal)
            temp=temp->Next;
        else{ ok=false; break; }
    }

    if(ok){
        t->Next=temp->Next;
        temp->Next=t;
    }
    else{
        cout<<"Invalid Position"<<endl;
    }
}

// NORMAL – Delete Beginning
void del_beg_normal(){
    if(HeadNormal==0) return;
    if(HeadNormal->Next==HeadNormal){
        delete HeadNormal;
        HeadNormal=0;
    }
    else{
        Track *temp=HeadNormal;
        while(temp->Next!=HeadNormal)
            temp=temp->Next;
        Track *del=HeadNormal;
        HeadNormal=HeadNormal->Next;
        temp->Next=HeadNormal;
        delete del;
    }
}

// NORMAL – Delete End
void del_end_normal(){
    if(HeadNormal==0) return;
    if(HeadNormal->Next==HeadNormal){
        delete HeadNormal;
        HeadNormal=0;
    }
    else{
        Track *temp=HeadNormal;
        while(temp->Next->Next!=HeadNormal)
            temp=temp->Next;
        Track *del=temp->Next;
        temp->Next=HeadNormal;
        delete del;
    }
}

// NORMAL – Delete by ID
void del_normal_id(int id){
    if(HeadNormal==0) return;
    if(HeadNormal->ID==id){
        del_beg_normal();
        return;
    }
    Track *temp=HeadNormal;
    bool ok=false;
    while(temp->Next!=HeadNormal){
        if(temp->Next->ID==id){
            ok=true;
            break;
        }
        temp=temp->Next;
    }
    if(ok){
        Track *del=temp->Next;
        temp->Next=del->Next;
        delete del;
    }
    else cout<<"Track Not Found"<<endl;
}

// NORMAL – Display
void display_normal(){
    if(HeadNormal==0){
        cout<<"Playlist Empty"<<endl;
        return;
    }
    Track *t=HeadNormal;
    do{
        cout<<t->ID<<" - "<<t->Name<<" - "<<t->Artist<<" - "<<t->Duration<<endl;
        t=t->Next;
    }while(t!=HeadNormal);
}

// PREMIUM – Insert Beginning
void beg_premium(int id,string t,string a,string al,float d){
    PTrack *n=new PTrack;
    n->ID=id; n->Title=t; n->Artist=a; n->Album=al; n->Duration=d;

    if(HeadPremium==0){
        HeadPremium=n;
        n->Next=n;
        n->Prev=n;
    }
    else{
        PTrack *last=HeadPremium->Prev;
        n->Next=HeadPremium;
        n->Prev=last;
        last->Next=n;
        HeadPremium->Prev=n;
        HeadPremium=n;
    }
}

// PREMIUM – Insert End
void end_premium(int id,string t,string a,string al,float d){
    PTrack *n=new PTrack;
    n->ID=id; n->Title=t; n->Artist=a; n->Album=al; n->Duration=d;

    if(HeadPremium==0){
        HeadPremium=n;
        n->Next=n;
        n->Prev=n;
    }
    else{
        PTrack *last=HeadPremium->Prev;
        last->Next=n;
        n->Prev=last;
        n->Next=HeadPremium;
        HeadPremium->Prev=n;
    }
}

// PREMIUM – Insert at Position
void ind_premium(int id,string t,string a,string al,float d,int pos){
    if(pos==1){
        beg_premium(id,t,a,al,d);
        return;
    }

    PTrack *n=new PTrack;
    n->ID=id; n->Title=t; n->Artist=a; n->Album=al; n->Duration=d;

    PTrack *temp=HeadPremium;
    bool ok=true;
    for(int i=2;i<pos;i++){
        if(temp->Next!=HeadPremium)
            temp=temp->Next;
        else{ ok=false; break; }
    }

    if(ok){
        n->Next=temp->Next;
        n->Prev=temp;
        temp->Next->Prev=n;
        temp->Next=n;
    }
    else{
        cout<<"Invalid Position"<<endl;
    }
}

// PREMIUM – Delete Beginning
void del_beg_premium(){
    if(HeadPremium==0) return;
    if(HeadPremium->Next==HeadPremium){
        delete HeadPremium;
        HeadPremium=0;
    }
    else{
        PTrack *last=HeadPremium->Prev;
        PTrack *del=HeadPremium;
        HeadPremium=HeadPremium->Next;
        HeadPremium->Prev=last;
        last->Next=HeadPremium;
        delete del;
    }
}

// PREMIUM – Delete End
void del_end_premium(){
    if(HeadPremium==0) return;
    if(HeadPremium->Next==HeadPremium){
        delete HeadPremium;
        HeadPremium=0;
    }
    else{
        PTrack *last=HeadPremium->Prev;
        PTrack *del=last;
        PTrack *newLast=last->Prev;
        newLast->Next=HeadPremium;
        HeadPremium->Prev=newLast;
        delete del;
    }
}

// PREMIUM – Delete Position
void del_pos_premium(int pos){
    if(HeadPremium==0) return;
    if(pos==1){
        del_beg_premium();
        return;
    }
    PTrack *temp=HeadPremium;
    bool ok=true;
    for(int i=1;i<pos;i++){
        temp=temp->Next;
        if(temp==HeadPremium){ ok=false; break; }
    }
    if(ok){
        temp->Prev->Next=temp->Next;
        temp->Next->Prev=temp->Prev;
        delete temp;
    }
    else cout<<"Invalid Position"<<endl;
}

// PREMIUM – Display Forward
void display_premium_fwd(){
    if(HeadPremium==0){
        cout<<"Playlist Empty"<<endl;
        return;
    }
    PTrack *t=HeadPremium;
    do{
        cout<<t->ID<<" - "<<t->Title<<" - "<<t->Artist<<" - "<<t->Album<<" - "<<t->Duration<<endl;
        t=t->Next;
    }while(t!=HeadPremium);
}

// PREMIUM – Display Reverse
void display_premium_rev(){
    if(HeadPremium==0){
        cout<<"Playlist Empty"<<endl;
        return;
    }
    PTrack *t=HeadPremium->Prev;
    PTrack *start=t;
    do{
        cout<<t->ID<<" - "<<t->Title<<" - "<<t->Artist<<" - "<<t->Album<<" - "<<t->Duration<<endl;
        t=t->Prev;
    }while(t!=start);
}

int main(){
    int type,choice,sub,id,pos;
    string n,a,al;
    float d;

    cout<<"Enter 1 for Normal User, 2 for Premium User: ";
    cin>>type;

    while(true){
        cout<<"\n1. Normal Playlist\n";
        if(type==2) cout<<"2. Premium Playlist\n";
        cout<<"3. Exit\n";
        cin>>choice;

        if(choice==1){
            cout<<"\n1.Insert Beg\n2.Insert End\n3.Insert Position\n4.Del Beg\n5.Del End\n6.Del by ID\n7.Display\n8.Back\n";
            cin>>sub;

            if(sub==1){ cin>>id>>n>>a>>d; beg_normal(id,n,a,d); }
            else if(sub==2){ cin>>id>>n>>a>>d; end_normal(id,n,a,d); }
            else if(sub==3){ cin>>id>>n>>a>>d>>pos; ind_normal(id,n,a,d,pos); }
            else if(sub==4){ del_beg_normal(); }
            else if(sub==5){ del_end_normal(); }
            else if(sub==6){ cin>>id; del_normal_id(id); }
            else if(sub==7){ display_normal(); }
        }

        else if(choice==2 && type==2){
            cout<<"\n1.Insert Beg\n2.Insert End\n3.Insert Position\n4.Del Beg\n5.Del End\n6.Del Position\n7.Display Fwd\n8.Display Rev\n9.Back\n";
            cin>>sub;

            if(sub==1){ cin>>id>>n>>a>>al>>d; beg_premium(id,n,a,al,d); }
            else if(sub==2){ cin>>id>>n>>a>>al>>d; end_premium(id,n,a,al,d); }
            else if(sub==3){ cin>>id>>n>>a>>al>>d>>pos; ind_premium(id,n,a,al,d,pos); }
            else if(sub==4){ del_beg_premium(); }
            else if(sub==5){ del_end_premium(); }
            else if(sub==6){ cin>>pos; del_pos_premium(pos); }
            else if(sub==7){ display_premium_fwd(); }
            else if(sub==8){ display_premium_rev(); }
        }

        else if(choice==3) break;
    }
}
