#include "pugixml.hpp"
#include <iostream>

int main() {
    pugi::xml_document doc;
    if (!doc.load_file("cat_item_iphone.xml")) return -1;

    // Traverse nodes or use XPath
    for (pugi::xml_node tool : doc.child("Profile").child("Tools").children("Tool")) {
        std::cout << "Tool: " << tool.attribute("Filename").value()
                  << " | Timeout: " << tool.attribute("Timeout").as_int() << "\n";
    }
    return 0;
}
