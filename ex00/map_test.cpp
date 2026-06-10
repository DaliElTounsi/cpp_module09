#include <iostream>
#include <string>
#include <map>


int main()
{
    std::map<std::string, double> map_test;

    map_test["2012-01-11"] = 7.1;
    map_test["2011-01-09"] = 0.32;
    map_test["2011-01-03"] = 0.3;

    std::cout << "la taille de la map : " << map_test.size() << std::endl;
    std::map<std::string, double>::iterator it;

    for(it = map_test.begin(); it != map_test.end(); ++it)
    {
        std::cout << "la cle : " << it->first << " la valeur : " << it->second << std::endl;
    }
    map_test["2011-01-03"] = 0.5;

    std::cout << " deuxieme boucle apres ajout : " << std::endl;
    std::cout << "--------------------------------------" << std::endl;
    for(it = map_test.begin(); it != map_test.end(); ++it)
    {
        std::cout << "la cle : " << it->first << " la valeur : " << it->second << std::endl;
    }

    it = map_test.find("2011-01-09");
    if (it != map_test.end())
        std::cout << "Trouvé : " << it->first << " -> " << it->second << std::endl;
    else
        std::cout << "Date non trouvée" << std::endl;
    it = map_test.find("2020-01-01");

    if (it != map_test.end())
        std::cout << "Trouvé : " << it->first << " -> " << it->second << std::endl;
    else
        std::cout << "Date non trouvée" << std::endl;

    std::string date = "2011-01-05";
    it = map_test.upper_bound(date);
    if (it == map_test.begin())
        std::cout << "Aucune date précédente disponible" << std::endl;
    else
    {
        --it;
        std::cout << "Date demandée : " << date << std::endl;
        std::cout << "Date utilisée : " << it->first << " -> " << it->second << std::endl;
    }
    return 0;
}

