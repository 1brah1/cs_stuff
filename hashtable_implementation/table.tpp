// Member functions of Table and Table::Filter
template <typename T>
void Table::addPrimitiveColumn(string name, const T& default_value)
{
    if(default_fields.get(name)!=nullptr)
    {
        return;
    }
    PrimitiveField<T>* new_f=new PrimitiveField<T> (name,default_value);
    default_fields.insert(name, new_f);
    BST<T, HashTable<Entry*>>* tree= new BST<T, HashTable<Entry*>>();
    index_trees.insert(name,static_cast<BaseBST*>(tree));
    vector<Entry*> current_entries= entries.to_vector();
    for (Entry* entry : current_entries)
    {
        // Index the entry's own value if it already has one, otherwise the default
        BST<string, BaseField*> fields = entry->getFields();
        BaseField** field_ptr = fields.get(name);
        const BaseField* field = field_ptr ? *field_ptr : new_f;
        field->handleAddEntryToIndexTree(tree,entry);
    }
}

template <typename T>
void Table::addListColumn(string name, const vector<T>& default_value)
{
    if(default_fields.get(name)!=nullptr)
    {
        return;
    }
    ListField<T>* new_f=new ListField<T> (name,default_value);
    default_fields.insert(name, new_f);
    BST<T, HashTable<Entry*>>* tree= new BST<T, HashTable<Entry*>>();
    index_trees.insert(name,static_cast<BaseBST*>(tree));
    vector<Entry*> current_entries= entries.to_vector();
    for (Entry* entry : current_entries)
    {
        // Index the entry's own value if it already has one, otherwise the default
        BST<string, BaseField*> fields = entry->getFields();
        BaseField** field_ptr = fields.get(name);
        const BaseField* field = field_ptr ? *field_ptr : new_f;
        field->handleAddEntryToIndexTree(tree,entry);
    }

}


void Table::addEntry(const Entry& entry) 
{
    Entry* new_entry = new Entry(entry);
    entries.insert(new_entry);

    BST<string, BaseField*> entry_fields = new_entry->getFields();

    std::vector<BaseField*> default_fields_vec = default_fields.getInorder();
    for (size_t i = 0; i < default_fields_vec.size(); i++) 
    {
        BaseField* default_field = default_fields_vec[i];
        string field_name = default_field->getName();
        
        // Access the field from the locally stored BST
        BaseField** entry_field_ptr = entry_fields.get(field_name);
        BaseBST** index_tree_ptr = index_trees.get(field_name);
        
        if (!index_tree_ptr) continue;
        BaseBST* index_tree = *index_tree_ptr;
        
        if (entry_field_ptr) 
        {
            (*entry_field_ptr)->handleAddEntryToIndexTree(index_tree, new_entry);
        } 
        else 
        {
            default_field->handleAddEntryToIndexTree(index_tree, new_entry);
        }
    }
}


void Table::copyColumns(const Table& other)
{
    vector<BaseField*> other_defaults = other.default_fields.getInorder();
    for (BaseField* field : other_defaults)
    {
        string col = field->getName();
        default_fields.insert(col, field->clone());

        // clone() keeps the key type of the index. The cloned contents point at
        // the other table's entries, so clear them and let addEntry() refill it.
        BaseBST** other_tree = other.index_trees.get(col);
        if (other_tree)
        {
            BaseBST* tree = (*other_tree)->clone();
            tree->clear();
            index_trees.insert(col, tree);
        }
    }
}


void Table::clear()
{
    vector<Entry*> entries_vector = entries.to_vector();
    for (Entry* entry : entries_vector)
    {
        delete entry;
    }
    vector<BaseField*> defaults_vector = default_fields.getInorder();
    for (BaseField* field : defaults_vector)
    {
        delete field;
    }
    vector<BaseBST*> index_vector = index_trees.getInorder();
    for (BaseBST* tree : index_vector)
    {
        delete tree;
    }
    entries = HashTable<Entry*>();
    default_fields.clear();
    index_trees.clear();
}


Table::Table(const Table& other)
{
    copyColumns(other);
    vector<Entry*> other_entries = other.entries.to_vector();
    for (Entry* entry : other_entries)
    {
        addEntry(*entry);
    }
}


Table& Table::operator=(const Table& other)
{
    if (this != &other)
    {
        clear();
        copyColumns(other);
        vector<Entry*> other_entries = other.entries.to_vector();
        for (Entry* entry : other_entries)
        {
            addEntry(*entry);
        }
    }
    return *this;
}


Table::~Table()
{
    clear();
}


template <typename T>
Table Table::Filter<T>::operator==(const T& value) const {
    Table result;
    result.copyColumns(*table);
    BaseBST** tree_ptr = table->index_trees.get(field_name);
    if (!tree_ptr) 
    {
        return result;
    }
    BaseBST* tree = *tree_ptr;
    BST<T, HashTable<Entry*>>* casted_tree = dynamic_cast<BST<T, HashTable<Entry*>>*>(tree);
    if (casted_tree) 
    {
        HashTable<Entry*>* entries_hashtable = casted_tree->get(value);
        if (entries_hashtable!=nullptr) 
        {
            vector<Entry*> vector_entry = entries_hashtable->to_vector();
            for (Entry* entry : vector_entry) 
            {
                result.addEntry(*entry);
            }
        }
    }

    return result;
}
