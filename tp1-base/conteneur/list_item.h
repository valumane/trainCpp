class list_item
{
private:
    int _val;
    list_item *_next;

public:
    list_item();
    list_item(int val);
    ~list_item() = default;

    int &val();
    list_item *next();

    void add(int val);
    int size();
    void clear();
    int get(int i);
};

list_item::list_item()
{
    this->_val = 0;
    this->_next = nullptr;
}
list_item::list_item(int val)
{
    this->_val = val;
    this->_next = nullptr;
}

int &list_item::val()
{
    return this->_val;
}

list_item *list_item::next()
{
    return this->_next;
}

// add
// utilisation l.add(3), ajoute a la fin
void list_item::add(int val)
{
    list_item *current = this;
    while (current->_next != nullptr)
    {
        current = current->_next;
    }
    list_item *newitem = new list_item(val);
    current->_next = newitem;
}

// size
// utilisation l.size(), taille de la liste
int list_item::size()
{
    list_item *current = this;

    int cpt = 0;
    while (current != nullptr)
    {
        cpt++;
        current = current->next();
    }
    return cpt;
}

// clear
//  utilisation l.clear(), met tout les elements a 0
void list_item::clear()
{
    list_item *current = this;
    while (current != nullptr)
    {
        current->val() = 0;
        current = current->next();
    }
}

int list_item::get(int i){
    list_item* current = this;
    for(int j = 0;j<i;j++){
        current = current->next();
    }
    return current->val();
}


// get
