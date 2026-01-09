
/*
Considering the following class hierarchy, define a C++ program that implements the following features.
a) Create 6 Person objects: 2 students, 2 workers, and 2 retirees. Provide at least the first name, last name, and age attributes for each person.
These values ​​can be assigned arbitrarily (for example, they can be drawn randomly).
For the age attribute, consider the following ranges:
a. Students are between 5 and 30 years old.
b. Workers are between 20 and 70 years old.
c. Retirees are between 65 and 95 years old.
b) Insert the created Person objects into a single BST, using age as the key. You can use the BST class implemented in bstT.cpp,
available in the repository.
c) Implement a C++ function that takes the BST as input and calculates the three average ages for each category and prints them. So the output will be a
mean age value for students, a value for workers, and a third value for retirees. The calculation must be implemented by performing a single
visit to the data structure.
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Person{
    public:
        string name; string surname;
        int eta;
    
        Person(const string&n,const string&s,int a){
            name=n; surname=s;
            eta=a;
        }
        virtual ~Person() =default;

};

class Student: public Person{
    public:
    Student(const string& n, const string& s, int a) : Person(n, s, a) {}
};
class Worker: public Person{
    public:
    Worker(const string& n, const string& s, int a) : Person(n, s, a) {}

};
class Retired: public Person{
    public:
    Retired(const string& n, const string& s, int a) : Person(n, s, a) {}
};

class Nodo{
    public:
    Nodo* dx;
    Nodo* sx;
    Nodo* father;
    Person *p;

    Nodo(Person* pers): p(pers), father(nullptr),dx(nullptr),sx(nullptr) {}
    ~Nodo() {delete p;}
};

class BST{
    private:
        Nodo* root;
        int num_elem;

    public:
        BST(): root(nullptr), num_elem(0) {}
        
        void insert(Person *pers){
            Nodo* nuovo= new Nodo(pers);
            Nodo* x=root;
            Nodo*f=nullptr;
            nuovo->dx=nuovo->sx=nuovo->father=nullptr;

            //search
            while(x!=nullptr){
                f=x;
                if(pers->eta < x->p->eta) x=x->sx;
                else x=x->dx;
            }

            //insert
            nuovo->father=f;
            if(f=nullptr) root=nuovo;
            else if(pers->eta < f->p->eta) f->sx=nuovo;
            else f->dx=nuovo;

            num_elem++;
        }

        void inOrder() const{inOrder(root);}
        void inOrder(Nodo* n)const{
            if(n){
                inOrder(n->dx);
                cout << n->p->eta << " " << endl;
                inOrder(n->sx);
            }
        }

        void stampalivello(Nodo* n,int level){
            if(n==nullptr){
                cout << "_\t";
                return;
            }
            if(level==0) cout << n->p->eta << "\t" << endl;
            else if(level>0){
                stampalivello(n->sx,level-1);
                stampalivello(n->dx,level-1);
            }
        }

        int getH(Nodo* n){
            if(n==nullptr) return 0;
            else{
                int lh=getH(n->sx);
                int rh=getH(n->dx);

                if(lh>rh) return(lh+1);
                else return(rh+1);
            }
        }

        Nodo* getLower(Nodo*n){
            while(n->sx!=nullptr){
                n=n->sx;
            }
            return n;
        }

        friend ostream& operator<<(ostream&out,BST&t){
            int h=t.getH(t.root);
            for(int i=0;i<h;i++){
                t.stampalivello(t.root,i);
                out << endl;
            }
            return out;
        }

        Nodo* canc(Nodo* n,Person p){
            if(n==nullptr) return nullptr;
            if(p.eta < n->p->eta){ //left search
                n->sx= canc(n->sx,p);
                if(n->sx) n->sx->father=n;
            }
            else if(p.eta > n->p->eta){ //right search
                n->dx= canc(n->dx,p);
                if(n->dx) n->dx->father= n;
            }
            else { //FOUNDED
                if(n->sx==nullptr){
                    Nodo* tmp=n->dx;
                    if(tmp) tmp->father=n->father;
                    delete n;
                    return tmp;
                }
                else if(n->dx=nullptr){
                    Nodo* tmp=n->sx;
                    if(tmp) tmp->father=n->father;
                    delete n;
                    return tmp;
                }
            }

            //2 child case
            Nodo* succ=getLower(n->dx);
            n->p = succ->p;
            n->dx= canc(n->dx,*(succ->p));
            if(n->dx) n->dx->father=n;

        }

        void remove(Person p){
            root=canc(root,p);
        }

        Nodo* getRoot(){return root;}
};

class Cardinal{
    private:
        BST t;

        void insertP(string name,string surname,int eta){
            if(eta < 30 && eta>5){
                t.insert(new Student(name,surname,eta));
            }
            else if(eta > 30 && eta <65){
                t.insert(new Worker(name,surname,eta));
                return;
            }
            else if(eta>65 && eta <95){
                t.insert(new Retired(name,surname,eta));
                return;
            }
            else{
                cout << "non valid age: " << eta << endl;
            }
        }

        void verifycat(Nodo*n, vector<int>&stud, vector<int>&work,vector<int>&ret)const{
            if(n){
                verifycat(n->sx,stud,work,ret);
                if(dynamic_cast<Student*>(n->p)) stud.push_back(n->p->eta);
                else if(dynamic_cast<Worker*>(n->p)) work.push_back(n->p->eta);
                else if(dynamic_cast<Retired*>(n->p)) ret.push_back(n->p->eta);
                verifycat(n->dx,stud,work,ret);
            }
        }

        float media(vector<int> a){
            float s=0;
            for(int i=0; i<a.size();i++){
                s=s+a[i];
            }
            return s/a.size();
        }

    public:
        void mediacategory(){
            vector<int> stud;
            vector<int> work;
            vector<int> ret;
            verifycat(t.getRoot(),stud,work,ret);

            float studmed=media(stud);
            float workmed=media(work);
            float retmed=media(ret);

            cout << endl << "Media calculate for category" << endl
            << "\t " << " Stud \t " << "  Work \t" << "Ret" << endl;
            cout << "eta medie: " << studmed << "  " << workmed << "   " << retmed << endl;

        }

};