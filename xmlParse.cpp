#include "pugixml.hpp"
#include <iostream>

int main(int argc, char *argv[]) {
    pugi::xml_document doc;
   
    
    if (!doc.load_file("cat_item_iphoneA.xml")) return -1;
    
  
    pugi::xml_node target = doc.child("unload").child("sc_cat_item");

    // All children of <child>
    for (pugi::xml_node grand_child : target.children()) {
        std::cout << grand_child.name() <<" :: " << grand_child.child_value() << std::endl;
    }
    //std::cout << "Program executes!" << std::endl;
    
        
    return 0;
}
