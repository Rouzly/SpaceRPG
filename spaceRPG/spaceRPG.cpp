//Да поможет мне бог(Алексей, если вы видите это сообщение, я не сошел с ума);
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <ctime>
#include <conio.h>
#include <windows.h>
#include "enums.h"
#include <fstream>
#include <map>
using namespace std;

class Inventory;
class DefenseModule;
class Tech;
class SpaceEvent;
class Colony;
class AlienEncounter;
class ResearchLab;
class SpaceSector;

string getStatusName(ExpeditionStatus status) {
    switch (status) {
    case ExpeditionStatus::PLANNING: return "Планируется";
    case ExpeditionStatus::IN_PROGRESS: return "В пути";
    case ExpeditionStatus::COMPLETED: return "Завершена";
    case ExpeditionStatus::FAILED: return "Провалена";
    case ExpeditionStatus::LOST: return "Потеряна";
    }
}

void SetColor(int textColor, int bgColor) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, (bgColor << 4) | textColor);
}
void printMenu(vector<string>v, int choise = -1) {
    for (int i = 0; i < v.size(); i++) {
        cout << "\t";
        if (i == choise) {
            SetColor(3, 0);
            cout << "\b\b->";
        }
        cout << v[i];
        if (i != choise) { cout << endl; }
        if (i == choise) {
            cout << "<-" << endl;
            SetColor(7, 0);
        }
    }
}
void normalize(vector<string>v, int& ch) {
    int siz = v.size();
    if (ch >= siz) { ch = 1; }
    else if (ch <= 0) { ch = siz - 1; }
}

class SpaceEntity {
protected:
    string name;
    int health, maxHealth, level, damage, defense;
public:
    SpaceEntity(string pname, int pmaxHealth, int plevel, int pdamage, int pdefense) :
        name{ pname }, maxHealth{ pmaxHealth }, health{ pmaxHealth }, level{ plevel }, damage{ pdamage }, defense{ pdefense } {
    }
    virtual void takeDamage(int dmg) {
        health -= dmg;
        if (health < 0) health = 0;
    }
    void setName(string value) {
        name = value;
    }
    virtual void attack(SpaceEntity* target) {
        target->takeDamage(this->damage);
        if (target->health <= 0) target->health = 0;
    }
    virtual void displayInfo() const = 0;
    virtual bool isAlive() const {
        return health != 0;
    }
    virtual ~SpaceEntity() {}
};

class Artifact {
protected:
    string name, description;
    int rarity;
    bool isConsumable;
    ArtifactType type;
public:
    Artifact(string pname, string pdesc, int prarity, bool pconsumable, ArtifactType ptype) :
        name(pname), description(pdesc), rarity(prarity), isConsumable(pconsumable), type(ptype) {
    }
    virtual void use(Colony* colony) = 0;
    string getName() {
        return name;
    }
    string getDescription() {
        return description;
    }
    int getRarity() {
        return rarity;
    }
    bool getIsConsumable() {
        return isConsumable;
    }
    ArtifactType getType() {
        return type;
    }
    virtual ~Artifact() {}
};

class Tech : public Artifact {
    int researchCost;
    vector<string> requirements;
    string bonusType;
    float bonusValue;
public:
    Tech(string name, string desc, int rarity, bool consumable,
        int cost, vector<string> reqs, string bonusType, float bonusValue)
        : Artifact(name, desc, rarity, consumable, ArtifactType::TECH_TYPE),
        researchCost(cost), requirements(reqs), bonusType(bonusType), bonusValue(bonusValue) {
    }
    int getresearchCost() {
        return researchCost;
    }
    vector<string> getrequirements() {
        return requirements;
    }
    string getBonusType() {
        return bonusType;
    }
    float getBonusValue() {
        return bonusValue;
    }
    void use(Colony* colony) override;
};

class DefenseModule : public Artifact {
    int bonusDefense, bonusAttack, energyConsumption;
public:
    void use(Colony* colony) override {}
};

class Inventory {
    int capicity;
    vector<Artifact*> items;
    int resources[4];
public:
    Inventory(int pcapicity) : capicity{ pcapicity } {
        for (int i = 0; i < 4; i++) resources[i] = 0;
    }
    void addArtifact(Artifact* item) {
        items.push_back(item);
    }
    int getResourceAmount(ResourceType type) {
        return(resources[int(type)]);
    }
    void setResourceAmount(ResourceType type, int value) {
        if (value < 0)  resources[int(type)] = 0;
        resources[int(type)] = value;
    }
    void removeArtifact(int index) {
        items.erase(items.begin() + index);
    }
    void addResource(ResourceType type, int amount) {
        resources[int(type)] += amount;
    }
    void consumeResource(ResourceType type, int amount) {
        resources[int(type)] -= amount;
    }
    void displayContents() {
        cout << "===НА СКЛАДЕ СОДЕРЖИТСЯ===" << endl;
        cout << "Артефакты: "; for (Artifact* temp : items) cout << temp->getName() << ", ";
        cout << "Еда: " << resources[0] << endl;
        cout << "Энергия: " << resources[1] << endl;
        cout << "Минералы: " << resources[2] << endl;
        cout << "Топливо: " << resources[3] << endl;
    }
    int getArtifactsCount() {
        return items.size();
    }
    Artifact* getArtifact(int num) {
        return items[num];
    }
    ~Inventory() {
        for (Artifact* item : items) {
            delete item;
        }
        items.clear();
    }
};

class Colony : public SpaceEntity {
    int population, morale;
    float researchPoints;
    Inventory* storage;
    DefenseModule* shield;
    DefenseModule* weapon;
    float productionMultiplier;
    float consumptionMultiplier;
    float researchMultiplier = 1.0;
    int expeditionDurationBonus = 0;
    int defenseBonus;
    int populationGrowthBonus;
    vector<string> activeTechBonus;
    float foodProduced = 0;
    float energyProduced = 0;
    float mineralsProduced = 0;
    int moraleProducedBonus;
    int housing;
    int farmLevel = 0;
    int powerPlantLevel = 0;
    int mineLevel = 0;
    int expeditionSpeedBonus = 0;
    ResearchLab* lab;
public:
    int calculatePopulationGrowth() {
        float morale_X = 0;
        float food_X = 1;
        int Population_growth = 0;

        if (this->getMorale() <= 20) morale_X = 0.5;
        if (this->getMorale() >= 21 and this->getMorale() <= 40) morale_X = 0.75;
        if (this->getMorale() >= 41 and this->getMorale() <= 60) morale_X = 1;
        if (this->getMorale() >= 61 and this->getMorale() <= 80) morale_X = 1.25;
        if (this->getMorale() >= 81 and this->getMorale() <= 100) morale_X = 1.5;
        if (this->getFood() < 100) food_X = 0.5;
        if (this->getFood() < 50) food_X = 0;

        Population_growth = (2 * morale_X) * food_X + populationGrowthBonus;
        if (Population_growth < 0) { cout << "Популяция не была увеличена" << endl; return 0; }
        cout << "Популяция выросла на: " << Population_growth << endl;
        return Population_growth;
    }
    void setPopulation(int value) {
        if (value < 0) population = 0;
        population = value;
    }
    void setResearchPoints(float value) {
        if (value < 0) researchPoints = 0;
        researchPoints = value;
    }
    void setMorale(int value) {
        if (value < 0) morale = 0;
        morale = value;
    }
    void setFood(int value) {
        if (value < 0) storage->setResourceAmount(ResourceType::FOOD, 0);
        storage->setResourceAmount(ResourceType::FOOD, value);
    }
    void setEnergy(int value) {
        if (value < 0) storage->setResourceAmount(ResourceType::ENERGY, 0);
        storage->setResourceAmount(ResourceType::ENERGY, value);
    }
    void setMineral(int value) {
        if (value < 0) storage->setResourceAmount(ResourceType::MINERALS, 0);
        storage->setResourceAmount(ResourceType::MINERALS, value);
    }
    void setFuel(int value) {
        if (value < 0) storage->setResourceAmount(ResourceType::FUEL, 0);
        storage->setResourceAmount(ResourceType::FUEL, value);
    }
    int getFood() const {
        return storage->getResourceAmount(ResourceType::FOOD);
    }
    int getEnergy() const {
        return storage->getResourceAmount(ResourceType::ENERGY);
    }
    int getMinerals() const {
        return storage->getResourceAmount(ResourceType::MINERALS);
    }
    int getFuel() const {
        return storage->getResourceAmount(ResourceType::FUEL);
    }
    int getPopulation() const {
        return population;
    }
    int getMorale() const {
        return morale;
    }
    int getHousing() const {
        return housing;
    }
    void setHousing(int value) {
        housing = value;
    }
    void addHousing(int value) {
        housing += value;
    }
    void addExpeditionDurationBonus(int value) {
        expeditionDurationBonus += value;
    }
    bool buildHousing() {
        if (getMinerals() >= 50) {
            setMineral(getMinerals() - 50);
            housing += 10;
            cout << "Построен жилой блок. Вместимость +10 (" << housing << ")" << endl;
            return true;
        }
        cout << "Недостаточно минералов!" << endl;
        return false;
    }
    bool upgradeFarm() {
        int cost = 50 + farmLevel * 30;
        if (getMinerals() >= cost) {
            setMineral(getMinerals() - cost);
            farmLevel++;
            addFoodProduction(5);
            cout << "Ферма улучшена до уровня " << farmLevel << "! +5 еды/день\n";
            return true;
        }
        cout << "Недостаточно минералов! Нужно " << cost << endl;
        return false;
    }

    bool upgradePowerPlant() {
        int cost = 50 + powerPlantLevel * 30;
        if (getMinerals() >= cost) {
            setMineral(getMinerals() - cost);
            powerPlantLevel++;
            addEnergyProduction(5);
            cout << "Электростанция улучшена до уровня " << powerPlantLevel << "! +5 энергии/день\n";
            return true;
        }
        cout << "Недостаточно минералов! Нужно " << cost << endl;
        return false;
    }

    bool upgradeMine() {
        int cost = 50 + mineLevel * 30;
        if (getMinerals() >= cost) {
            setMineral(getMinerals() - cost);
            mineLevel++;
            addMineralsProduction(5);
            cout << "Шахта улучшена до уровня " << mineLevel << "! +5 минералов/день\n";
            return true;
        }
        cout << "Недостаточно минералов! Нужно " << cost << endl;
        return false;
    }
    bool upgradeExpeditionSpeed() {
        int cost = 100;
        if (getMinerals() >= cost) {
            setMineral(getMinerals() - cost);
            expeditionSpeedBonus++;
            cout << "Скорость экспедиций увеличена! -1 день\n";
            return true;
        }
        cout << "Недостаточно минералов! Нужно " << cost << endl;
        return false;
    }
    Colony(string name, ResearchLab* plab)
        : SpaceEntity(name, 1000, 1, 0, 0) {
        population = 50;
        morale = 70;
        productionMultiplier = 1.0f;
        consumptionMultiplier = 0.0f;
        defenseBonus = 0;
        populationGrowthBonus = 0;
        moraleProducedBonus = 0;
        researchPoints = 100;
        housing = 60;
        lab = plab;

        storage = new Inventory(20);

        storage->addResource(ResourceType::FOOD, 500);
        storage->addResource(ResourceType::ENERGY, 400);
        storage->addResource(ResourceType::MINERALS, 200);
        storage->addResource(ResourceType::FUEL, 100);

        foodProduced = 0;
        energyProduced = 0;
        mineralsProduced = 0;

        shield = nullptr;
        weapon = nullptr;
    }
    void addFood(int amount) {
        storage->addResource(ResourceType::FOOD, amount);
    }
    void consumeFood(int amount) {
        storage->consumeResource(ResourceType::FOOD, amount);
    }
    void addEnergy(int amount) {
        storage->addResource(ResourceType::ENERGY, amount);
    }
    void consumeEnergy(int amount) {
        storage->consumeResource(ResourceType::ENERGY, amount);
    }
    void addMinerals(int amount) {
        storage->addResource(ResourceType::MINERALS, amount);
    }
    void consumeMinerals(int amount) {
        storage->consumeResource(ResourceType::MINERALS, amount);
    }
    void addFuel(int amount) {
        storage->addResource(ResourceType::FUEL, amount);
    }
    void consumeFuel(int amount) {
        storage->consumeResource(ResourceType::FUEL, amount);
    }
    void addArtifact(Artifact* item) {
        storage->addArtifact(item);
    }
    void addResearchMulti(float value) {
        researchMultiplier += value;
    }
    int getExpeditionDurationBonus() const {
        return expeditionDurationBonus;
    }
    void addResearchPoints(float value) {
        researchPoints += value;
    }
    int getFarmLevel() const { return farmLevel; }
    int getPowerPlantLevel() const { return powerPlantLevel; }
    int getMineLevel() const { return mineLevel; }
    int getExpeditionSpeedBonus() const { return expeditionSpeedBonus; }
    int getNextFarmCost() const { return 50 + farmLevel * 30; }
    int getNextPowerPlantCost() const { return 50 + powerPlantLevel * 30; }
    int getNextMineCost() const { return 50 + mineLevel * 30; }
    int getNextExpeditionCost() const { return 100 + expeditionSpeedBonus * 30; }
    void consumeResources() {
        int food_consumed = population * 2;
        int currentFood = getFood();
        if (currentFood >= food_consumed) {
            int actualConsumption = food_consumed * (1.0f - consumptionMultiplier);
            consumeFood(actualConsumption);
        }
        else {
            int deficit = food_consumed - currentFood;
            consumeFood(currentFood);
            int starving = deficit / 2;
            losePopulation(starving);
            changeMorale(-10);
            cout << "Нехватка еды! Потеряно " << starving << " колонистов.\n";
        }
        int energy_consumed = population;
        int currentEnergy = getEnergy();
        if (currentEnergy >= energy_consumed) {
            int actualConsumption = energy_consumed * (1.0f - consumptionMultiplier);
            storage->consumeResource(ResourceType::ENERGY, actualConsumption);
        }
        else {
            storage->consumeResource(ResourceType::ENERGY, currentEnergy);
            changeMorale(-5);
            cout << "Отключение энергии! Производство снижено, мораль падает.\n";
        }
    }
    void produceResources() {
        float moraleBonus = 1.0f + (morale / 100.0f);
        int foodProd = static_cast<int>(population * 0.5 * moraleBonus * productionMultiplier);
        int energyProd = static_cast<int>(population * 0.3 * moraleBonus * productionMultiplier);
        int mineralsProd = static_cast<int>(population * 0.2 * moraleBonus * productionMultiplier);
        float reserachPointProd = population * 0.1 * (1 + morale / 100.f) * researchMultiplier;
        foodProd += foodProduced;
        energyProd += energyProduced;
        mineralsProd += mineralsProduced;
        researchPoints += reserachPointProd;
        storage->addResource(ResourceType::FOOD, foodProd);
        storage->addResource(ResourceType::ENERGY, energyProd);
        storage->addResource(ResourceType::MINERALS, mineralsProd);
        cout << "Произведено: +" << foodProd << " еды, +" << energyProd << " энергии, +" << mineralsProd << " минералов, " << reserachPointProd << " очков науки\n";
    }
    void gainPopulation(int amount) {
        int totalGrowth = amount + amount * populationGrowthBonus;
        if (population + totalGrowth > housing) {
            population = housing;
            cout << "Недостаточно жилья! Население не может расти" << endl;
        }
        else {
            population += totalGrowth;
        }
    }
    void losePopulation(int amount) {
        population -= amount;
        if (population <= 0) { population = 0; }
    }
    void changeMorale(int amount) {
        morale += amount + amount * moraleProducedBonus;
        if (morale > 100) { morale = 100; }
        else if (morale < 0) { morale = 0; }
    }
    bool checkGameOver() {
        if (population <= 0) return true;
        if (health <= 0) return true;
        else return false;
    }
    void displayInfo() const override {
        cout << "=== КОЛОНИЯ ===\n";
        cout << "Население: " << population << "\n";
        cout << "Еда: " << getFood() << "\n";
        cout << "Энергия: " << getEnergy() << "\n";
        cout << "Минералы: " << getMinerals() << "\n";
        cout << "Топливо: " << getFuel() << "\n";
        cout << "Мораль: " << morale << "\n";
        cout << "Очки науки: " << static_cast<int>(researchPoints) << "\n";
        cout << "Прочность: " << health << "/" << maxHealth << "\n";
    }
    void takeDamage(int dmg) override {
        int totalDefense = defense + defenseBonus;
        dmg -= totalDefense;
        if (dmg < 1) dmg = 1;
        health -= dmg;
        if (health <= 0) health = 0;
    }
    bool spendResources(int foodCost, int energyCost, int mineralsCost, float researchCost) {
        if (getFood() < foodCost) return false;
        if (getEnergy() < energyCost) return false;
        if (getMinerals() < mineralsCost) return false;
        if (researchPoints < researchCost) return false;

        if (foodCost > 0) storage->consumeResource(ResourceType::FOOD, foodCost);
        if (energyCost > 0) storage->consumeResource(ResourceType::ENERGY, energyCost);
        if (mineralsCost > 0) storage->consumeResource(ResourceType::MINERALS, mineralsCost);
        researchPoints -= researchCost;

        return true;
    }

    Artifact* findArtifactByName(Colony* colony, string name);

    float getresearchPoints() {
        return researchPoints;
    }
    void addProductionMultiplier(float value) {
        productionMultiplier += value;
    }
    void setProductionMultiplier(float value) {
        productionMultiplier = value;
    }
    void addConsumptionReduction(float value) {
        consumptionMultiplier += value;
    }
    void addDefenseBonus(int value) {
        defenseBonus += value;
    }
    int getDefenseBonus() {
        return defenseBonus;
    }
    void addPopulationGrowth(int value) {
        populationGrowthBonus += value;
    }
    void addFoodProduction(float value) {
        foodProduced += value;
    }
    void addEnergyProduction(float value) {
        energyProduced += value;
    }
    void addMineralsProduction(float value) {
        mineralsProduced += value;
    }
    void addMoraleBonus(int value) {
        moraleProducedBonus += value;
    }
    vector<string> getActiveTechBonus() {
        return activeTechBonus;
    }
    Inventory* getStorage() {
        return storage;
    }
    void addActiveTechBonus(string TechBonus) {
        activeTechBonus.push_back(TechBonus);
    }
    ResearchLab* getLab() {
        return lab;
    }
    ~Colony() {
        delete storage;
        delete weapon;
        delete shield;
    }
};

class ResearchLab {
    string labName;
    int level;
    vector<Tech*> availableTechs;
    vector<Tech*> reseachedTechs;
public:
    ResearchLab() {
        level = 1;
        labName = "Лаборатория";
    }
    void showTech() {
        for (int i = 0; i < availableTechs.size(); i++) {
            cout << availableTechs[i]->getName() << endl;
        }
    }
    bool techInResearched(Tech* temp) {
        for (Tech* i : reseachedTechs) {
            if (i->getName() == temp->getName()) return true;
        }
        return false;
    }
    bool researchTech(int techIndex, Colony* colony) {
        if (techIndex < 0 || techIndex >= availableTechs.size()) {
            cout << "Неверный индекс технологии!\n";
            return false;
        }
        Tech* tech = availableTechs[techIndex];

        if (colony->getresearchPoints() < tech->getresearchCost()) {
            cout << "Недостаточно очков науки! Нужно: "
                << tech->getresearchCost() << ", есть: "
                << colony->getresearchPoints() << "\n";
            return false;
        }
        for (string requiredTechName : tech->getrequirements()) {
            bool found = false;
            for (Tech* owned : reseachedTechs) {
                if (owned->getName() == requiredTechName) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                cout << "Требуется сначала изучить: " << requiredTechName << "\n";
                return false;
            }
        }
        bool success = colony->spendResources(0, 0, 0, tech->getresearchCost());
        if (!success) {
            cout << "Ошибка при списании ресурсов!\n";
            return false;
        }
        cout << "Технология " << tech->getName() << " изучена!\n";
        tech->use(colony);
        reseachedTechs.push_back(tech);
        availableTechs.erase(availableTechs.begin() + techIndex);
        return true;
    }
    void setAvailableTechs(vector<Tech*> value) {
        for (Tech* temp : availableTechs) {
            delete temp;
        }
        availableTechs.clear();
        availableTechs = value;
    }
    void setReseachedTechs(vector<Tech*> value) {
        for (Tech* temp : reseachedTechs) {
            delete temp;
        }
        reseachedTechs.clear();
        reseachedTechs = value;
    }
    void addTechForResearch(Tech* tech) {
        availableTechs.push_back(tech);
    }
    void addTech(Tech* tech) {
        reseachedTechs.push_back(tech);
    }
    vector<Tech*> getReseachedTech() {
        return reseachedTechs;
    }
    vector<Tech*> getAviableTech() {
        return availableTechs;
    }
    ~ResearchLab() {
        for (Tech* tech : availableTechs) {
            delete tech;
        }
    }
};

class SpaceEvent {
protected:
    string eventName;
    int difficultyLevel, rewardExp;
    int rewadrsResources[4];
    ResearchLab* lab;
public:
    SpaceEvent(string name, int difficulty, int exp, int food, int energy, int minerals, int artifacts, ResearchLab* plab) {
        eventName = name;
        difficultyLevel = difficulty;
        rewardExp = exp;
        rewadrsResources[0] = food;
        rewadrsResources[1] = energy;
        rewadrsResources[2] = minerals;
        rewadrsResources[3] = artifacts;
        lab = plab;
    }
    virtual void resolveEvent(Colony* colony);
    void displayInfo() const {
        cout << "===НАСТУПИЛО СОБЫТИЕ:===" << eventName << endl;
        cout << "Сложность: " << difficultyLevel << endl;
        cout << "Если событие закончится удачно, вы получитие следующие ресурсы: " << endl;
        cout << "Очки иследования: " << rewardExp << endl;
        cout << "Еда: " << rewadrsResources[0] << endl;
        cout << "Энергия: " << rewadrsResources[1] << endl;
        cout << "Минералы: " << rewadrsResources[2] << endl;
        if (rewadrsResources[3] != 0) cout << "Артефакты: " << rewadrsResources[3];
    }
    virtual void specialConsequence(Colony* colony) = 0;
};
class AlienEncounter :public SpaceEvent {
public:
    AlienEncounter(string name, int difficulty, int exp, int food, int energy, int minerals, int artifacts, ResearchLab* plab)
        : SpaceEvent(name, difficulty, exp, food, energy, minerals, artifacts, plab) {
    }
    void specialConsequence(Colony* colony) override {
        cout << "===ПРИШЕЛЬЦЫ ПРИБЫЛИ НА ВАШУ ПЛАНЕТУ===\n";
    }
};

class AbandonedShip : public SpaceEvent {
public:
    AbandonedShip(string name, int difficulty, int exp, int food, int energy, int minerals, int artifacts, ResearchLab* plab)
        : SpaceEvent(name, difficulty, exp, food, energy, minerals, artifacts, plab) {
    }
    void specialConsequence(Colony* colony) override {
        vector<string> emptyReqs;
        if (rand() % 10 > 5) {
            Tech* AncientKnows = new Tech(
                "Архив древних знаний",
                "Ускоряет иследования",
                3, false, 0, emptyReqs, "production_multiplier", 0.15f
            );
            if (!lab->techInResearched(AncientKnows)) {
                lab->addTech(AncientKnows);
                cout << "===НАЙДЕН АРХИВ ДРЕВНИХ ЗНАНИЙ===\n";
            }
        }
    }
};

class MeteorShower : public SpaceEvent {
public:
    MeteorShower(string name, int difficulty, int exp, int food, int energy, int minerals, int artifacts, ResearchLab* plab)
        : SpaceEvent(name, difficulty, exp, food, energy, minerals, artifacts, plab) {
    }
    void specialConsequence(Colony* colony) override {
        vector<string> options = { "Включить защитные щиты (30 минералов)", "Принять удар" };
        int choice = 0;
        bool needRefresh = true;

        while (true) {
            if (needRefresh) {
                system("cls");
                cout << "\n\t=== " << eventName << " ===\n";
                cout << "\tМетеоритный дождь приближается к колонии!\n\n";
                printMenu(options, choice);
                needRefresh = false;
            }

            int key = _getch();
            if (key == 0 || key == 224) {
                key = _getch();
                switch (key) {
                case 72:
                    choice--;
                    if (choice < 0) choice = options.size() - 1;
                    needRefresh = true;
                    break;
                case 80:
                    choice++;
                    if (choice >= options.size()) choice = 0;
                    needRefresh = true;
                    break;
                }
            }
            else if (key == 13) {
                switch (choice) {
                case 0:
                    if (colony->getMinerals() >= 30) {
                        colony->setMineral(colony->getMinerals() - 30);
                        colony->takeDamage(5);
                        cout << "Щиты активированы! Урон снижен до 5." << endl;
                    }
                    else {
                        cout << "Недостаточно минералов!" << endl;
                        colony->takeDamage(15);
                        cout << "Колония получила 15 урона" << endl;
                    }
                    _getch();
                    break;
                case 1:
                    colony->takeDamage(15);
                    cout << "Колония получила 15 урона" << endl;
                    _getch();
                    break;
                }
                break;
            }
        }
    }
};

class EnergyStorm : public SpaceEvent {
public:
    EnergyStorm(string name, int difficulty, int exp, int food, int energy, int minerals, int artifacts, ResearchLab* plab)
        : SpaceEvent(name, difficulty, exp, food, energy, minerals, artifacts, plab) {
    }
    void specialConsequence(Colony* colony) override {
        vector<string> options = { "Усилить щиты (40 энергии)", "Эвакуировать сектор", "Принять удар" };
        int choice = 0;
        bool needRefresh = true;
        while (true) {
            if (needRefresh) {
                system("cls");
                cout << "\n\t=== " << eventName << " ===\n";
                cout << "\tЭнергетический шторм накрывает колонию!\n\n";
                printMenu(options, choice);
                needRefresh = false;
            }
            int key = _getch();
            if (key == 0 || key == 224) {
                key = _getch();
                switch (key) {
                case 72: choice--; if (choice < 0) choice = options.size() - 1; needRefresh = true; break;
                case 80: choice++; if (choice >= options.size()) choice = 0; needRefresh = true; break;
                }
            }
            else if (key == 13) {
                switch (choice) {
                case 0:
                    if (colony->getEnergy() >= 40) {
                        colony->setEnergy(colony->getEnergy() - 40);
                        cout << "Щиты выдержали! Урона нет.\n";
                    }
                    else {
                        cout << "Недостаточно энергии! Шторм наносит урон.\n";
                        colony->takeDamage(15);
                    }
                    break;
                case 1:
                    if (colony->getFuel() >= 20) {
                        colony->setFuel(colony->getFuel() - 20);
                        cout << "Колония эвакуирована. Потерь нет.\n";
                    }
                    else {
                        cout << "Недостаточно топлива! Потери неизбежны.\n";
                        colony->losePopulation(5);
                        colony->takeDamage(10);
                    }
                    break;
                case 2:
                    colony->takeDamage(25);
                    colony->addEnergy(30);
                    cout << "Колония получила 25 урона, но аккумулировала 30 энергии!\n";
                    break;
                }
                _getch();
                break;
            }
        }
    }
};

class AncientArtifact : public SpaceEvent {
public:
    AncientArtifact(string name, int difficulty, int exp, int food, int energy, int minerals, int artifacts, ResearchLab* plab)
        : SpaceEvent(name, difficulty, exp, food, energy, minerals, artifacts, plab) {
    }
    void specialConsequence(Colony* colony) override {
        vector<string> options = { "Активировать немедленно", "Исследовать осторожно", "Продать информацию", "Игнорировать" };
        int choice = 0;
        bool needRefresh = true;
        while (true) {
            if (needRefresh) {
                system("cls");
                cout << "\n\t=== " << eventName << " ===\n";
                cout << "\tВаши учёные обнаружили древнюю конструкцию!\n\n";
                printMenu(options, choice);
                needRefresh = false;
            }
            int key = _getch();
            if (key == 0 || key == 224) {
                key = _getch();
                switch (key) {
                case 72: choice--; if (choice < 0) choice = options.size() - 1; needRefresh = true; break;
                case 80: choice++; if (choice >= options.size()) choice = 0; needRefresh = true; break;
                }
            }
            else if (key == 13) {
                switch (choice) {
                case 0:
                    if (rand() % 100 < 60) {
                        cout << "Артефакт активирован! Вы получаете новую технологию.\n";
                        vector<Tech*> techs = colony->getLab()->getAviableTech();
                        if (!techs.empty()) {
                            int idx = rand() % techs.size();
                            colony->getLab()->researchTech(idx, colony);
                        }
                        else {
                            colony->addResearchPoints(100);
                            cout << "Нет доступных технологий. Получено +100 очков науки.\n";
                        }
                    }
                    else {
                        cout << "Артефакт взорвался! Колония получила урон.\n";
                        colony->takeDamage(15);
                        colony->setEnergy(colony->getEnergy() - 30);
                    }
                    break;
                case 1:
                    if (colony->getEnergy() >= 20) {
                        colony->setEnergy(colony->getEnergy() - 20);
                        cout << "Осторожное исследование увенчалось успехом!\n";
                        colony->addResearchPoints(80);
                        colony->addMinerals(40);
                    }
                    else {
                        cout << "Недостаточно энергии для исследования!\n";
                        colony->takeDamage(10);
                    }
                    break;
                case 2:
                    colony->addMinerals(60);
                    colony->addFuel(30);
                    cout << "Вы продали информацию о находке. Получено 60 минералов и 30 топлива.\n";
                    break;
                case 3:
                    cout << "Вы решили не трогать артефакт.\n";
                    break;
                }
                _getch();
                break;
            }
        }
    }
};

class GhostShip : public SpaceEvent {
public:
    GhostShip(string name, int difficulty, int exp, int food, int energy, int minerals, int artifacts, ResearchLab* plab)
        : SpaceEvent(name, difficulty, exp, food, energy, minerals, artifacts, plab) {
    }
    void specialConsequence(Colony* colony) override {
        vector<string> options = { "Абордаж", "Дипломатический контакт", "Уничтожить", "Игнорировать" };
        int choice = 0;
        bool needRefresh = true;
        while (true) {
            if (needRefresh) {
                system("cls");
                cout << "\n\t=== " << eventName << " ===\n";
                cout << "\tИз туманности появился корабль-призрак!\n\n";
                printMenu(options, choice);
                needRefresh = false;
            }
            int key = _getch();
            if (key == 0 || key == 224) {
                key = _getch();
                switch (key) {
                case 72: choice--; if (choice < 0) choice = options.size() - 1; needRefresh = true; break;
                case 80: choice++; if (choice >= options.size()) choice = 0; needRefresh = true; break;
                }
            }
            else if (key == 13) {
                switch (choice) {
                case 0:
                    if (colony->getPopulation() >= 8) {
                        colony->losePopulation(8);
                        if (rand() % 100 < 70) {
                            colony->addMinerals(80);
                            colony->addFuel(40);
                            cout << "Абордаж успешен! Получено 80 минералов и 40 топлива.\n";
                        }
                        else {
                            cout << "Абордаж провален! Экипаж не вернулся.\n";
                        }
                    }
                    else {
                        cout << "Недостаточно колонистов для абордажа!\n";
                    }
                    break;
                case 1:
                    if (colony->getEnergy() >= 20) {
                        colony->setEnergy(colony->getEnergy() - 20);
                        if (rand() % 100 < 50) {
                            colony->addMinerals(50);
                            cout << "Удалось наладить контакт! Получено 50 минералов.\n";
                        }
                        else {
                            cout << "Пришельцы не идут на контакт.\n";
                        }
                    }
                    else {
                        cout << "Недостаточно энергии для перевода!\n";
                    }
                    break;
                case 2:
                    if (colony->getMinerals() >= 25) {
                        colony->setMineral(colony->getMinerals() - 25);
                        colony->addMinerals(60);
                        colony->addFuel(30);
                        cout << "Корабль уничтожен! Получено 60 минералов и 30 топлива.\n";
                        colony->changeMorale(-5);
                    }
                    else {
                        cout << "Недостаточно минералов для атаки!\n";
                    }
                    break;
                case 3:
                    cout << "Вы решили уйти.\n";
                    break;
                }
                _getch();
                break;
            }
        }
    }
};

class AggressivePatrol : public SpaceEvent {
public:
    AggressivePatrol(string name, int difficulty, int exp, int food, int energy, int minerals, int artifacts, ResearchLab* plab)
        : SpaceEvent(name, difficulty, exp, food, energy, minerals, artifacts, plab) {
    }
    void specialConsequence(Colony* colony) override {
        vector<string> options = { "Вступить в бой", "Откупиться (50 минералов)", "Отступить" };
        int choice = 0;
        bool needRefresh = true;
        while (true) {
            if (needRefresh) {
                system("cls");
                cout << "\n\t=== " << eventName << " ===\n";
                cout << "\tАгрессивный патруль пришельцев атакует колонию!\n\n";
                printMenu(options, choice);
                needRefresh = false;
            }
            int key = _getch();
            if (key == 0 || key == 224) {
                key = _getch();
                switch (key) {
                case 72: choice--; if (choice < 0) choice = options.size() - 1; needRefresh = true; break;
                case 80: choice++; if (choice >= options.size()) choice = 0; needRefresh = true; break;
                }
            }
            else if (key == 13) {
                switch (choice) {
                case 0:
                    if (colony->getDefenseBonus() > 5) {
                        colony->losePopulation(3);
                        colony->addMinerals(40);
                        cout << "Бой выигран! Потеряно 3 колониста, получено 40 минералов.\n";
                    }
                    else {
                        colony->losePopulation(8);
                        colony->takeDamage(20);
                        cout << "Бой проигран! Потеряно 8 колонистов, колония повреждена.\n";
                    }
                    break;
                case 1:
                    if (colony->getMinerals() >= 50) {
                        colony->setMineral(colony->getMinerals() - 50);
                        cout << "Пришельцы приняли дань и ушли.\n";
                    }
                    else {
                        cout << "Недостаточно минералов! Пришельцы атакуют.\n";
                        colony->losePopulation(5);
                        colony->takeDamage(15);
                    }
                    break;
                case 2:
                    cout << "Вы отступили. Колония потеряла 3 колонистов.\n";
                    colony->losePopulation(3);
                    break;
                }
                _getch();
                break;
            }
        }
    }
};

class DiplomaticMission : public SpaceEvent {
public:
    DiplomaticMission(string name, int difficulty, int exp, int food, int energy, int minerals, int artifacts, ResearchLab* plab)
        : SpaceEvent(name, difficulty, exp, food, energy, minerals, artifacts, plab) {
    }
    void specialConsequence(Colony* colony) override {
        vector<string> options = { "Обменять еду на минералы", "Предложить технологию", "Уйти" };
        int choice = 0;
        bool needRefresh = true;
        while (true) {
            if (needRefresh) {
                system("cls");
                cout << "\n\t=== " << eventName << " ===\n";
                cout << "\tПосланники пришельцев прибыли для переговоров!\n\n";
                printMenu(options, choice);
                needRefresh = false;
            }
            int key = _getch();
            if (key == 0 || key == 224) {
                key = _getch();
                switch (key) {
                case 72: choice--; if (choice < 0) choice = options.size() - 1; needRefresh = true; break;
                case 80: choice++; if (choice >= options.size()) choice = 0; needRefresh = true; break;
                }
            }
            else if (key == 13) {
                switch (choice) {
                case 0:
                    if (colony->getFood() >= 50) {
                        colony->setFood(colony->getFood() - 50);
                        colony->addMinerals(80);
                        cout << "Обмен成功! -50 еды, +80 минералов.\n";
                    }
                    else {
                        cout << "Недостаточно еды для обмена!\n";
                    }
                    break;
                case 1: {
                    vector<Tech*> techs = colony->getLab()->getAviableTech();
                    if (!techs.empty()) {
                        int idx = rand() % techs.size();
                        cout << "Вы передали технологию " << techs[idx]->getName() << " пришельцам.\n";
                        colony->getLab()->researchTech(idx, colony);
                        colony->addResearchPoints(50);
                        colony->changeMorale(10);
                    }
                    else {
                        cout << "Нет доступных технологий для обмена!\n";
                    }
                    break;
                }
                case 2:
                    cout << "Вы вежливо отказались и разошлись.\n";
                    break;
                }
                _getch();
                break;
            }
        }
    }
};

class AncientRelic : public SpaceEvent {
public:
    AncientRelic(string name, int difficulty, int exp, int food, int energy, int minerals, int artifacts, ResearchLab* plab)
        : SpaceEvent(name, difficulty, exp, food, energy, minerals, artifacts, plab) {
    }
    void specialConsequence(Colony* colony) override {
        vector<string> options = { "Забрать реликвию", "Изучить на месте", "Призвать подкрепление", "Уйти" };
        int choice = 0;
        bool needRefresh = true;
        while (true) {
            if (needRefresh) {
                system("cls");
                cout << "\n\t=== " << eventName << " ===\n";
                cout << "\tНайдена древняя реликвия могущественной цивилизации!\n\n";
                printMenu(options, choice);
                needRefresh = false;
            }
            int key = _getch();
            if (key == 0 || key == 224) {
                key = _getch();
                switch (key) {
                case 72: choice--; if (choice < 0) choice = options.size() - 1; needRefresh = true; break;
                case 80: choice++; if (choice >= options.size()) choice = 0; needRefresh = true; break;
                }
            }
            else if (key == 13) {
                switch (choice) {
                case 0:
                    colony->addResearchPoints(200);
                    colony->addHousing(15);
                    cout << "Реликвия активирована! +200 очков науки, +15 жилья.\n";
                    break;
                case 1:
                    if (colony->getEnergy() >= 30) {
                        colony->setEnergy(colony->getEnergy() - 30);
                        colony->addResearchPoints(150);
                        cout << "Исследование раскрыло тайны! +150 очков науки.\n";
                    }
                    else {
                        cout << "Недостаточно энергии для исследования!\n";
                    }
                    break;
                case 2:
                    colony->gainPopulation(10);
                    cout << "Подкрепление прибыло! +10 колонистов.\n";
                    break;
                case 3:
                    cout << "Вы решили не рисковать.\n";
                    break;
                }
                _getch();
                break;
            }
        }
    }
};
class WanderingTrader : public SpaceEvent {
public:
    WanderingTrader(string name, int difficulty, int exp, int food, int energy, int minerals, int artifacts, ResearchLab* plab)
        : SpaceEvent(name, difficulty, exp, food, energy, minerals, artifacts, plab) {
    }
    void specialConsequence(Colony* colony) override {
        vector<string> options = { "Купить минералы (30 еды)", "Купить топливо (20 минералов)", "Отказаться" };
        int choice = 0;
        bool needRefresh = true;
        while (true) {
            if (needRefresh) {
                system("cls");
                cout << "\n\t=== " << eventName << " ===\n";
                cout << "\tМимо пролетает торговый корабль!\n\n";
                printMenu(options, choice);
                needRefresh = false;
            }
            int key = _getch();
            if (key == 0 || key == 224) {
                key = _getch();
                switch (key) {
                case 72: choice--; if (choice < 0) choice = options.size() - 1; needRefresh = true; break;
                case 80: choice++; if (choice >= options.size()) choice = 0; needRefresh = true; break;
                }
            }
            else if (key == 13) {
                switch (choice) {
                case 0:
                    if (colony->getFood() >= 30) {
                        colony->setFood(colony->getFood() - 30);
                        colony->addMinerals(40);
                        cout << "Обмен завершён! -30 еды, +40 минералов.\n";
                    }
                    else {
                        cout << "Недостаточно еды!\n";
                    }
                    break;
                case 1:
                    if (colony->getMinerals() >= 20) {
                        colony->setMineral(colony->getMinerals() - 20);
                        colony->addFuel(25);
                        cout << "Обмен завершён! -20 минералов, +25 топлива.\n";
                    }
                    else {
                        cout << "Недостаточно минералов!\n";
                    }
                    break;
                case 2:
                    cout << "Торговец улетел.\n";
                    break;
                }
                _getch();
                break;
            }
        }
    }
};

class Refugees : public SpaceEvent {
public:
    Refugees(string name, int difficulty, int exp, int food, int energy, int minerals, int artifacts, ResearchLab* plab)
        : SpaceEvent(name, difficulty, exp, food, energy, minerals, artifacts, plab) {
    }
    void specialConsequence(Colony* colony) override {
        vector<string> options = { "Принять беженцев", "Отказать", "Потребовать плату (20 минералов)" };
        int choice = 0;
        bool needRefresh = true;
        while (true) {
            if (needRefresh) {
                system("cls");
                cout << "\n\t=== " << eventName << " ===\n";
                cout << "\tГруппа беженцев просит убежища!\n\n";
                printMenu(options, choice);
                needRefresh = false;
            }
            int key = _getch();
            if (key == 0 || key == 224) {
                key = _getch();
                switch (key) {
                case 72: choice--; if (choice < 0) choice = options.size() - 1; needRefresh = true; break;
                case 80: choice++; if (choice >= options.size()) choice = 0; needRefresh = true; break;
                }
            }
            else if (key == 13) {
                switch (choice) {
                case 0:
                    if (colony->getHousing() > colony->getPopulation()) {
                        colony->gainPopulation(5);
                        cout << "Беженцы приняты! +5 колонистов.\n";
                    }
                    else {
                        cout << "Недостаточно жилья! Беженцы ушли.\n";
                        colony->changeMorale(-5);
                    }
                    break;
                case 1:
                    cout << "Беженцы ушли. Мораль падает.\n";
                    colony->changeMorale(-10);
                    break;
                case 2:
                    if (colony->getMinerals() >= 20) {
                        colony->setMineral(colony->getMinerals() - 20);
                        colony->gainPopulation(3);
                        cout << "Беженцы заплатили и остались. +3 колониста.\n";
                    }
                    else {
                        cout << "Недостаточно минералов! Беженцы ушли.\n";
                        colony->changeMorale(-5);
                    }
                    break;
                }
                _getch();
                break;
            }
        }
    }
};

class Scientists : public SpaceEvent {
public:
    Scientists(string name, int difficulty, int exp, int food, int energy, int minerals, int artifacts, ResearchLab* plab)
        : SpaceEvent(name, difficulty, exp, food, energy, minerals, artifacts, plab) {
    }
    void specialConsequence(Colony* colony) override {
        vector<string> options = { "Предоставить убежище", "Предоставить лабораторию", "Отказать" };
        int choice = 0;
        bool needRefresh = true;
        while (true) {
            if (needRefresh) {
                system("cls");
                cout << "\n\t=== " << eventName << " ===\n";
                cout << "\tУчёные просят разрешить провести исследования на вашей базе!\n\n";
                printMenu(options, choice);
                needRefresh = false;
            }
            int key = _getch();
            if (key == 0 || key == 224) {
                key = _getch();
                switch (key) {
                case 72: choice--; if (choice < 0) choice = options.size() - 1; needRefresh = true; break;
                case 80: choice++; if (choice >= options.size()) choice = 0; needRefresh = true; break;
                }
            }
            else if (key == 13) {
                switch (choice) {
                case 0:
                    colony->addResearchPoints(30);
                    colony->changeMorale(5);
                    cout << "Учёные остались. +30 очков науки, +5 морали.\n";
                    break;
                case 1:
                    if (colony->getEnergy() >= 30) {
                        colony->setEnergy(colony->getEnergy() - 30);
                        colony->addResearchPoints(80);
                        cout << "Учёные в восторге! +80 очков науки.\n";
                    }
                    else {
                        cout << "Недостаточно энергии! Учёные ушли.\n";
                    }
                    break;
                case 2:
                    cout << "Учёные ушли.\n";
                    colony->changeMorale(-5);
                    break;
                }
                _getch();
                break;
            }
        }
    }
};

class SpaceSector;

Artifact* Colony::findArtifactByName(Colony* colony, string name) {
    Inventory* storage = colony->getStorage();
    for (int i = 0; i < storage->getArtifactsCount(); i++) {
        Artifact* art = storage->getArtifact(i);
        if (art->getName() == name) return art;
    }
    vector<Tech*> techs = colony->getLab()->getAviableTech();
    for (Tech* tech : techs) {
        if (tech->getName() == name) return tech;
    }
    vector<Tech*> researched = colony->getLab()->getReseachedTech();
    for (Tech* tech : researched) {
        if (tech->getName() == name) return tech;
    }
    return nullptr;
}

class Expedition {
    string expeditionName;
    int requiredCrew;
    int duration;
    int expeditionDurationBonus = 0;
    SpaceSector* targetSector;
    ExpeditionStatus status;
    map<Artifact*, int> Reward_Artifact;
    map<string, int> Reward_Artifact_names;
    map<int, int> Reward_Resource;
public:
    Expedition(string name, int reqCrew, int dur, SpaceSector* sector, map<Artifact*, int> artReward, map<int, int> resReward, map<string, int> pReward_Artifact_names);
    ExpeditionStatus getStatus() const {
        return status;
    }
    string getName() const {
        return expeditionName;
    }
    int getDuration() const {
        return duration;
    }
    void addExpeditionDurationBonus(int value) {
        expeditionDurationBonus += value;
    }
    int getCrew() const {
        return requiredCrew;
    }
    SpaceSector* getTargetSector() {
        return targetSector;
    }
    map<string, int> getArtifactRewardNames() {
        return Reward_Artifact_names;
    }
    map<Artifact*, int> getArtifactReward() {
        return Reward_Artifact;
    }
    map<int, int> getResouceReward() {
        return Reward_Resource;
    }
    bool launchExpedition(SpaceSector* sector, Colony* colony);
    void processDay() {
        duration -= 1;
        if (duration == 0) {
            status = ExpeditionStatus::COMPLETED;
        }
    }
    void completeExpedition(SpaceSector* sector, Colony* colony);
};

class SpaceSector {
    vector<SpaceSector*> sectors;
    Colony* colony;
    int currentSectorId;
    SpaceSector* currentSector;
    string sectorName;
    string sectorDescription;
    int dayCounter;
    int dangerLevel;
    vector<Expedition*> expeditions;
    vector<SpaceEvent*> possibleEvents;
    int sectorId;
public:
    SpaceSector(int pDanger, int pid, string pname, string pdisc) {
        sectorName = pname;
        sectorDescription = pdisc;
        dangerLevel = pDanger;
        colony = nullptr;
        currentSectorId = 0;
        dayCounter = 0;
        sectorId = pid;
        currentSector = this;
    }
    vector<SpaceSector*>& getSectors() {
        return sectors;
    }
    Colony* getColony() {
        return colony;
    }
    int getSectorID() const {
        return sectorId;
    }
    string getName() const {
        return sectorName;
    }
    string getDescription() const {
        return sectorDescription;
    }
    SpaceSector* getCurrentSector() const {
        return currentSector;
    }
    void setCurrentSector(SpaceSector* sector) {
        currentSector = sector;
    }
    void processExpeditions() {
        for (int i = 0; i < expeditions.size(); i++) {
            expeditions[i]->processDay();
            if (expeditions[i]->getStatus() == ExpeditionStatus::COMPLETED) {
                expeditions[i]->completeExpedition(currentSector, colony);
                delete expeditions[i];
                expeditions.erase(expeditions.begin() + i);
                i--;
            }
        }
    }
    bool moveToSector(int sectorId) {
        SpaceSector* target = getSectorById(sectorId);
        if (!target) {
            cout << "Сектор не найден!" << endl;
            return false;
        }
        if (target == currentSector) {
            cout << "Вы уже в этом секторе!" << endl;
            return false;
        }
        if (colony->getFuel() < 10) {
            cout << "Недостаточно топлива! Нужно 10 единиц." << endl;
            return false;
        }
        colony->setFuel(colony->getFuel() - 10);
        currentSector = target;
        cout << "Перемещение в " << target->getName() << ". Потрачено 10 топлива." << endl;
        return true;
    }

    void saveGame() {
        vector<Tech*> aviableTechs = colony->getLab()->getAviableTech();
        vector<Tech*> researchedTechs = colony->getLab()->getReseachedTech();
        vector<Expedition*> expeditions = this->getExpeditions();
        ofstream save("save.txt");
        save << "population=" << colony->getPopulation() << endl;
        save << "researchPoints=" << colony->getresearchPoints() << endl;
        save << "morale=" << colony->getMorale() << endl;
        save << "food=" << colony->getFood() << endl;
        save << "energy=" << colony->getEnergy() << endl;
        save << "minerals=" << colony->getMinerals() << endl;
        save << "fuel=" << colony->getFuel() << endl;
        save << "day=" << dayCounter << endl;
        save << "housing=" << colony->getHousing() << endl;
        save << "currentSectorId=" << currentSector->getId() << endl;
        save << "aviableTechs_count=" << aviableTechs.size() << endl;
        for (int i = 0; i < aviableTechs.size(); i++) {
            save << "aviableTech_name=" << aviableTechs[i]->getName() << endl;
            save << "aviableTech_disc=" << aviableTechs[i]->getDescription() << endl;
            save << "aviableTech_rarity = " << aviableTechs[i]->getRarity() << endl;
            save << "aviableTech_cons=" << aviableTechs[i]->getIsConsumable() << endl;
            save << "aviableTech_cost=" << aviableTechs[i]->getresearchCost() << endl;
            save << "aviableTech_reqs=";
            for (int j = 0; j < aviableTechs[i]->getrequirements().size(); j++) {
                save << aviableTechs[i]->getrequirements()[j];
                if (j < aviableTechs[i]->getrequirements().size() - 1) {
                    save << ",";
                }
            }
            save << endl;
            save << "aviableTech_bonustype=" << aviableTechs[i]->getBonusType() << endl;
            save << "aviableTech_bonusvalue=" << aviableTechs[i]->getBonusValue() << endl;
        }
        save << endl;
        save << "researchedTechs_count=" << researchedTechs.size() << endl;
        for (int i = 0; i < researchedTechs.size(); i++) {
            save << "researchedTech_name=" << researchedTechs[i]->getName() << endl;
            save << "researchedTech_disc=" << researchedTechs[i]->getDescription() << endl;
            save << "researchedTech_rarity=" << researchedTechs[i]->getRarity() << endl;
            save << "researchedTech_cons=" << researchedTechs[i]->getIsConsumable() << endl;
            save << "researchedTech_cost=" << researchedTechs[i]->getresearchCost() << endl;
            save << "researchedTech_reqs=";
            for (int j = 0; j < researchedTechs[i]->getrequirements().size(); j++) {
                save << researchedTechs[i]->getrequirements()[j];
                if (j < researchedTechs[i]->getrequirements().size() - 1) {
                    save << ",";
                }
            }
            save << endl;
            save << "researchedTech_bonustype=" << researchedTechs[i]->getBonusType() << endl;
            save << "researchedTech_bonusvalue=" << researchedTechs[i]->getBonusValue() << endl;
        }
        save << "Expedition_count=" << expeditions.size() << endl;
        for (int i = 0; i < expeditions.size(); i++) {
            save << "Expedition_name=" << expeditions[i]->getName() << endl;
            save << "Expedition_reqCrew=" << expeditions[i]->getCrew() << endl;
            save << "Expedition_dur=" << expeditions[i]->getDuration() << endl;
            save << "Expedition_sector_id=" << expeditions[i]->getTargetSector()->getId() << endl;
            save << "Expedition_art_Reward_count=" << expeditions[i]->getArtifactReward().size() << endl;
            for (auto& pair : expeditions[i]->getArtifactRewardNames()) {
                save << "Expedition_art_Reward_key=" << pair.first << endl;
                save << "Expedition_art_Reward_value=" << pair.second << endl;
            }
            save << "Expedition_res_Reward_count=" << expeditions[i]->getResouceReward().size() << endl;
            for (auto& pair : expeditions[i]->getResouceReward()) {
                save << "Expedition_res_Reward_key=" << pair.first << endl;
                save << "Expedition_res_Reward_value=" << pair.second << endl;
            }
            save << endl;
        }
        save.close();
    }
    int loadGame() {
        ifstream file("save.txt");
        if (!file.is_open()) {
            return -1;
        }
        vector<Tech*> temp_aviableTechs;
        vector<Tech*> temp_researchedTechs;
        vector<Expedition*> temp_expeditions;
        int sectorID = 0;
        string line;
        while (getline(file, line)) {
            if (line.find("name=") == 0) {
                colony->setName(line.substr(5));
            }
            if (line.find("population=") == 0) {
                colony->setPopulation(stoi(line.substr(11)));
            }
            if (line.find("researchPoints=") == 0) {
                colony->setResearchPoints(stof(line.substr(15)));
            }
            if (line.find("morale=") == 0) {
                colony->setMorale(stoi(line.substr(7)));
            }
            if (line.find("food=") == 0) {
                colony->setFood(stoi(line.substr(5)));
            }
            if (line.find("energy=") == 0) {
                colony->setEnergy(stoi(line.substr(7)));
            }
            if (line.find("minerals=") == 0) {
                colony->setMineral(stoi(line.substr(9)));
            }
            if (line.find("fuel=") == 0) {
                colony->setFuel(stoi(line.substr(5)));
            }
            if (line.find("day=") == 0) {
                setDay(stoi(line.substr(4)));
            }
            if (line.find("housing=") == 0) {
                colony->setHousing(stoi(line.substr(8)));
            }
            if (line.find("currentSectorId=") == 0) {
                sectorID = stoi(line.substr(16));
            }
            if (line.find("aviableTechs_count=") == 0) {
                int count = stoi(line.substr(19));
                string temp_name, temp_disc, temp_bonusType;
                int temp_rarity = 0, temp_cost = 0;
                bool temp_cons = 0;
                vector<string> temp_reqs;
                float temp_bonusValue = 0;
                for (int i = 0; i < count; i++) {
                    temp_name = ""; temp_disc = ""; temp_bonusType = ""; temp_rarity = 0; temp_cost = 0;
                    temp_cons = 0; temp_reqs.clear(); temp_bonusValue = 0.f;
                    getline(file, line);
                    if (line.find("aviableTech_name=") == 0) {
                        temp_name = line.substr(17);
                    }
                    getline(file, line);
                    if (line.find("aviableTech_disc=") == 0) {
                        temp_disc = line.substr(17);
                    }
                    getline(file, line);
                    if (line.find("aviableTech_rarity=") == 0) {
                        temp_rarity = stoi(line.substr(19));
                    }
                    getline(file, line);
                    if (line.find("aviableTech_cons=") == 0) {
                        temp_cons = stoi(line.substr(17));
                    }
                    getline(file, line);
                    if (line.find("aviableTech_cost=") == 0) {
                        temp_cost = stoi(line.substr(17));
                    }
                    getline(file, line);
                    if (line.find("aviableTech_reqs=") == 0) {
                        string temp;
                        stringstream ss(line.substr(17));
                        while (getline(ss, temp, ',')) {
                            temp_reqs.push_back(temp);
                        }
                    }
                    getline(file, line);
                    if (line.find("aviableTech_bonustype=") == 0) {
                        temp_bonusType = line.substr(22);
                    }
                    getline(file, line);
                    if (line.find("aviableTech_bonusvalue=") == 0) {
                        temp_bonusValue = stof(line.substr(23));
                    }
                    Tech* temp = new Tech(temp_name, temp_disc, temp_rarity, temp_cons,
                        temp_cost, temp_reqs, temp_bonusType, temp_bonusValue);
                    temp_aviableTechs.push_back(temp);
                }
            }
            if (line.find("researchedTechs_count=") == 0) {
                int count = stoi(line.substr(22));
                string temp_name, temp_disc, temp_bonusType;
                int temp_rarity = 0, temp_cost = 0;
                bool temp_cons = 0;
                vector<string> temp_reqs;
                float temp_bonusValue = 0;
                for (int i = 0; i < count; i++) {
                    temp_name = ""; temp_disc = ""; temp_bonusType = ""; temp_rarity = 0; temp_cost = 0;
                    temp_cons = 0; temp_reqs.clear(); temp_bonusValue = 0.f;
                    getline(file, line);
                    if (line.find("researchedTech_name=") == 0) {
                        temp_name = line.substr(20);
                    }
                    getline(file, line);
                    if (line.find("researchedTech_disc=") == 0) {
                        temp_disc = line.substr(20);
                    }
                    getline(file, line);
                    if (line.find("researchedTech_rarity=") == 0) {
                        temp_rarity = stoi(line.substr(22));
                    }
                    getline(file, line);
                    if (line.find("researchedTech_cons=") == 0) {
                        temp_cons = stoi(line.substr(20));
                    }
                    getline(file, line);
                    if (line.find("researchedTech_cost=") == 0) {
                        temp_cost = stoi(line.substr(20));
                    }
                    getline(file, line);
                    if (line.find("researchedTech_reqs=") == 0) {
                        string temp;
                        stringstream ss(line.substr(20));
                        while (getline(ss, temp, ',')) {
                            temp_reqs.push_back(temp);
                        }
                    }
                    getline(file, line);
                    if (line.find("researchedTech_bonustype=") == 0) {
                        temp_bonusType = line.substr(25);
                    }
                    getline(file, line);
                    if (line.find("researchedTech_bonusvalue=") == 0) {
                        temp_bonusValue = stof(line.substr(26));
                    }
                    Tech* temp = new Tech(temp_name, temp_disc, temp_rarity, temp_cons,
                        temp_cost, temp_reqs, temp_bonusType, temp_bonusValue);
                    temp_researchedTechs.push_back(temp);
                }
            }
            if (line.find("Expedition_count=") == 0) {
                int count = stoi(line.substr(17));
                string temp_name;
                int temp_reqCrew, temp_dur, temp_sectorID;
                map<Artifact*, int> temp_artReward;
                map<int, int> temp_resReward;
                map<string, int> tempArtifactNames;
                SpaceSector* temp_Sector;
                for (int i = 0; i < count; i++) {
                    temp_name = ""; temp_reqCrew = 0; temp_dur = 0; temp_sectorID = 0;
                    temp_artReward.clear(); temp_resReward.clear(); temp_Sector = nullptr; tempArtifactNames.clear();
                    getline(file, line);
                    if (line.find("Expedition_name=") == 0) {
                        temp_name = line.substr(16);
                    }
                    getline(file, line);
                    if (line.find("Expedition_reqCrew=") == 0) {
                        temp_reqCrew = stoi(line.substr(19));
                    }
                    getline(file, line);
                    if (line.find("Expedition_dur=") == 0) {
                        temp_dur = stoi(line.substr(15));
                    }
                    getline(file, line);
                    if (line.find("Expedition_sector_id=") == 0) {
                        temp_sectorID = stoi(line.substr(21));
                        temp_Sector = this->getSectorById(temp_sectorID);
                    }
                    getline(file, line);
                    if (line.find("Expedition_art_Reward_count=") == 0) {
                        int count = stoi(line.substr(28));
                        for (int j = 0; j < count; j++) {
                            getline(file, line);
                            string key = line.substr(26);
                            getline(file, line);
                            int value = stoi(line.substr(28));
                            tempArtifactNames[key] = value;
                        }
                    }
                    getline(file, line);
                    if (line.find("Expedition_res_Reward_count=") == 0) {
                        int count = stoi(line.substr(28));
                        for (int j = 0; j < count; j++) {
                            getline(file, line);
                            int key = stoi(line.substr(26));
                            getline(file, line);
                            int value = stoi(line.substr(28));
                            temp_resReward[key] = value;
                        }
                    }
                    getline(file, line);
                    for (auto& pair : tempArtifactNames) {
                        Artifact* art = colony->findArtifactByName(colony, pair.first);
                        if (art != nullptr) {
                            temp_artReward[art] = pair.second;
                        }
                    }
                    Expedition* temp = new Expedition(temp_name, temp_reqCrew, temp_dur, temp_Sector, temp_artReward, temp_resReward, tempArtifactNames);
                    temp_expeditions.push_back(temp);
                }
            }
        }
        colony->getLab()->setAvailableTechs(temp_aviableTechs);
        colony->getLab()->setReseachedTechs(temp_researchedTechs);
        setExpeditions(temp_expeditions);
        return sectorID;
    }
    void setColony(Colony* c) { colony = c; }
    void setDay(int value) {
        if (value < 0) dayCounter = 0;
        dayCounter = value;
    }
    void scanSector() {}
    void moveToSector(int sectorId, Colony* colony) {
    }
    void setExpeditions(vector<Expedition*> temp) {
        expeditions = temp;
    }
    void triggerRandomEvent() {
        if (currentSector->possibleEvents.empty() || !colony) return;
        if (rand() % 10 > 8) {
            int eventIndex = rand() % currentSector->possibleEvents.size();
            SpaceEvent* event = currentSector->possibleEvents[eventIndex];
            event->resolveEvent(colony);
        }
    }
    void addEvent(SpaceEvent* event) {
        possibleEvents.push_back(event);
    }
    void addExpedition(Expedition* exp) {
        expeditions.push_back(exp);
    }
    int getExpeditionCount() {
        return expeditions.size();
    }
    int getId() const { return sectorId; }
    vector<Expedition*> getExpeditions() {
        return expeditions;
    }
    void processEvent(SpaceEvent* event) {
        if (event && colony) {
            event->resolveEvent(colony);
        }
    }
    SpaceSector* getSectorById(int id) {
        if (this->getId() == id) {
            return this;
        }
        for (SpaceSector* sector : sectors) {
            if (sector->getId() == id) {
                return sector;
            }
        }
        return nullptr;
    }
    void showResearchMenu() {
        vector<Tech*> tempTeches = colony->getLab()->getAviableTech();
        vector<string> techesName;
        for (int i = 0; i < tempTeches.size(); i++) {
            techesName.push_back(tempTeches[i]->getName() + "   " + to_string(tempTeches[i]->getresearchCost()));
        }
        techesName.push_back("Показать изученные технологии");
        techesName.push_back("Назад");
        int choice = 0;
        bool needRefresh = true;

        while (true) {
            if (needRefresh) {
                system("cls");
                cout << "\n";
                cout << "\t===ЛАБОРАТОРИЯ | Доступно очков науки: " << colony->getresearchPoints() << "===\n\n";
                printMenu(techesName, choice);
                needRefresh = false;
            }

            int key = _getch();

            if (key == 0 || key == 224) {
                key = _getch();
                switch (key) {
                case 72:
                    choice--;
                    if (choice < 0) choice = techesName.size() - 1;
                    needRefresh = true;
                    break;
                case 80:
                    choice++;
                    if (choice >= techesName.size()) choice = 0;
                    needRefresh = true;
                    break;
                }
            }
            else if (key == 13) {
                if (choice == techesName.size() - 1) {
                    break;
                }
                if (choice == techesName.size() - 2) {
                    vector<Tech*> researchedTech = colony->getLab()->getReseachedTech();
                    if (researchedTech.empty()) cout << "Нет изученных технологий" << endl;
                    for (int i = 0; i < researchedTech.size(); i++) { cout << researchedTech[i]->getName() << endl; }
                    cout << "\nНажмите любую клавишу...";
                    _getch();
                    needRefresh = true;
                }
                else {
                    bool success = colony->getLab()->researchTech(choice, colony);
                    if (success) {
                        techesName.erase(techesName.begin() + choice);
                        tempTeches.erase(tempTeches.begin() + choice);
                    }
                    cout << "\nНажмите любую клавишу...";
                    _getch();
                    needRefresh = true;
                }
            }
            else if (key == 'q') break;
        }
    }

    void showExpeditionMenu() {
        vector<Expedition*> tempExpeditions = this->getExpeditions();
        vector<string> expeditionMenu;
        for (int i = 0; i < tempExpeditions.size(); i++) {
            expeditionMenu.push_back(tempExpeditions[i]->getName() + "   " + to_string(tempExpeditions[i]->getDuration()) + "   "
                + getStatusName(tempExpeditions[i]->getStatus()) + "   " + to_string(tempExpeditions[i]->getCrew()));
        }
        expeditionMenu.push_back("Новая экспедиция");
        expeditionMenu.push_back("Назад");
        int choice = 0;
        bool needRefresh = true;

        while (true) {
            if (needRefresh) {
                system("cls");
                cout << "\n";
                cout << "\t===ЭКСПЕДИЦИИ===\n";
                cout << "\tАктивных экспедиций: " << tempExpeditions.size() << "\n\n";
                printMenu(expeditionMenu, choice);
                needRefresh = false;
            }

            int key = _getch();
            if (key == 0 || key == 224) {
                key = _getch();
                switch (key) {
                case 72: choice--; if (choice < 0) choice = expeditionMenu.size() - 1; needRefresh = true; break;
                case 80: choice++; if (choice >= expeditionMenu.size()) choice = 0; needRefresh = true; break;
                }
            }
            else if (key == 13) {
                if (choice == expeditionMenu.size() - 1) {
                    break;
                }
                if (choice == expeditionMenu.size() - 2) {
                    vector<string> expeditionTypes = {
                        "Разведка (3 дня, 5 чел)",
                        "Добыча ресурсов (4 дня, 8 чел)",
                        "Научная экспедиция (4 дня, 6 чел)",
                        "Торговая миссия (5 дней, 7 чел)",
                        "Назад"
                    };
                    int typeChoice = 0;
                    bool typeRefresh = true;

                    while (true) {
                        if (typeRefresh) {
                            system("cls");
                            cout << "\n";
                            cout << "\t===ВЫБОР ТИПА ЭКСПЕДИЦИИ===\n";
                            cout << "\tНаселение: " << colony->getPopulation() << "\n\n";
                            printMenu(expeditionTypes, typeChoice);
                            typeRefresh = false;
                        }

                        int key2 = _getch();
                        if (key2 == 0 || key2 == 224) {
                            key2 = _getch();
                            switch (key2) {
                            case 72: typeChoice--; if (typeChoice < 0) typeChoice = expeditionTypes.size() - 1; typeRefresh = true; break;
                            case 80: typeChoice++; if (typeChoice >= expeditionTypes.size()) typeChoice = 0; typeRefresh = true; break;
                            }
                        }
                        else if (key2 == 13) {
                            if (typeChoice == expeditionTypes.size() - 1) {
                                break;
                            }

                            string expName;
                            int reqCrew, duration;
                            map<int, int> resources;

                            if (typeChoice == 0) {
                                expName = "Разведка";
                                reqCrew = 5;
                                duration = 3;
                                resources = {
                                    {static_cast<int>(ResourceType::FOOD), 30},
                                    {static_cast<int>(ResourceType::ENERGY), 20},
                                    {static_cast<int>(ResourceType::MINERALS), 15},
                                    {static_cast<int>(ResourceType::FUEL), 5}
                                };
                            }
                            else if (typeChoice == 1) {
                                expName = "Добыча ресурсов";
                                reqCrew = 8;
                                duration = 4;
                                resources = {
                                    {static_cast<int>(ResourceType::FOOD), 20},
                                    {static_cast<int>(ResourceType::ENERGY), 15},
                                    {static_cast<int>(ResourceType::MINERALS), 60},
                                    {static_cast<int>(ResourceType::FUEL), 20}
                                };
                            }
                            else if (typeChoice == 2) {
                                expName = "Научная экспедиция";
                                reqCrew = 6;
                                duration = 4;
                                resources = {
                                    {static_cast<int>(ResourceType::FOOD), 25},
                                    {static_cast<int>(ResourceType::ENERGY), 25},
                                    {static_cast<int>(ResourceType::MINERALS), 10},
                                    {static_cast<int>(ResourceType::FUEL), 5}
                                };
                            }
                            else if (typeChoice == 3) {
                                expName = "Торговая миссия";
                                reqCrew = 7;
                                duration = 5;
                                resources = {
                                    {static_cast<int>(ResourceType::FOOD), 40},
                                    {static_cast<int>(ResourceType::ENERGY), 20},
                                    {static_cast<int>(ResourceType::MINERALS), 30},
                                    {static_cast<int>(ResourceType::FUEL), 15}
                                };
                            }

                            Expedition* temp = new Expedition(expName, reqCrew, duration, this, {}, resources, {});
                            bool success = temp->launchExpedition(this, colony);
                            if (success) {
                                this->addExpedition(temp);
                                cout << "Экспедиция \"" << expName << "\" отправлена!\n";
                            }
                            else {
                                delete temp;
                            }
                            _getch();
                            typeRefresh = true;
                            needRefresh = true;
                            break;
                        }
                        else if (key2 == 'q') break;
                    }
                    needRefresh = true;
                }
            }
            else if (key == 'q') break;
        }
    }

    void showConstructionMenu() {
        vector<string> ConstructMenu = {
            "Жилой блок (50 минералов)",
            "Ферма (" + to_string(colony->getNextFarmCost()) + " минералов)",
            "Электростанция (" + to_string(colony->getNextPowerPlantCost()) + " минералов)",
            "Шахта (" + to_string(colony->getNextMineCost()) + " минералов)",
            "Экспедиционный центр (" + to_string(colony->getNextExpeditionCost()) + " минералов)",
            "Назад"
        };
        int choice = 0;
        bool needRefresh = true;

        while (true) {
            if (needRefresh) {
                system("cls");
                cout << "\n";
                cout << "\t===СТРОИТЕЛЬСТВО===\n";
                cout << "\tЖилье: " << colony->getPopulation() << "/" << colony->getHousing() << "\n";
                cout << "\tФермы: ур. " << colony->getFarmLevel() << " (+" << colony->getFarmLevel() * 5 << " еды)\n";
                cout << "\tЭлектростанции: ур. " << colony->getPowerPlantLevel() << " (+" << colony->getPowerPlantLevel() * 5 << " энергии)\n";
                cout << "\tШахты: ур. " << colony->getMineLevel() << " (+" << colony->getMineLevel() * 5 << " минералов)\n";
                cout << "\tСкорость экспедиций: -" << colony->getExpeditionSpeedBonus() << " день\n";
                cout << "\tМинералов: " << colony->getMinerals() << "\n\n";
                printMenu(ConstructMenu, choice);
                needRefresh = false;
            }

            int key = _getch();
            if (key == 0 || key == 224) {
                key = _getch();
                switch (key) {
                case 72: choice--; if (choice < 0) choice = ConstructMenu.size() - 1; needRefresh = true; break;
                case 80: choice++; if (choice >= ConstructMenu.size()) choice = 0; needRefresh = true; break;
                }
            }
            else if (key == 13) {
                if (choice == ConstructMenu.size() - 1) break;
                switch (choice) {
                case 0: colony->buildHousing(); break;
                case 1: colony->upgradeFarm(); break;
                case 2: colony->upgradePowerPlant(); break;
                case 3: colony->upgradeMine(); break;
                case 4: colony->upgradeExpeditionSpeed(); break;
                }
                cout << "\nНажмите любую клавишу...";
                _getch();
                needRefresh = true;
            }
            else if (key == 'q') break;
        }
    }

    void showMoveMenu() {
        vector<string> moveMenu;
        for (SpaceSector* temp : currentSector->getSectors()) {
            moveMenu.push_back(temp->getName() + "(" + to_string(temp->getDangerLevel()) + ")");
        }
        moveMenu.push_back("Назад");
        int choice = 0;
        bool needRefresh = true;
        while (true) {
            if (needRefresh) {
                system("cls");
                cout << "\n";
                cout << "\t===ВЫБОР СЕКТОРА ДЛЯ ПЕРЕМЕЩЕНИЯ===";
                cout << "\n\tТопливо: " << colony->getFuel() << "\n\tТекущий сектор: " << currentSector->getName() << "\n\n";
                printMenu(moveMenu, choice);
                needRefresh = false;
            }

            int key = _getch();

            if (key == 0 || key == 224) {
                key = _getch();
                switch (key) {
                case 72:
                    choice--;
                    if (choice < 0) choice = moveMenu.size() - 1;
                    needRefresh = true;
                    break;
                case 80:
                    choice++;
                    if (choice >= moveMenu.size()) choice = 0;
                    needRefresh = true;
                    break;
                }
            }
            else if (key == 13) {
                if (choice == moveMenu.size() - 1) {
                    break;
                }
                else {
                    int sectorId = currentSector->getSectors()[choice]->getId();
                    moveToSector(sectorId);
                    cout << "\nНажмите любую клавишу...";
                    _getch();
                    needRefresh = true;
                }
            }
            else if (key == 'q') break;
        }
    }

    void runGameLoop() {
        vector<string> menuItems = { "Завершить день", "Инвентарь", "Исследования", "Экспедиции", "Строительство", "Переместиться", "Выход" };
        int choice = 0;
        bool needRefresh = true;
        while (true) {
            if (needRefresh) {
                if (colony->checkGameOver()) {
                    system("cls");
                    cout << "=== ИГРА ОКОНЧЕНА ===\n";
                    cout << "Колония уничтожена!\n";
                    remove("save.txt");
                    break;
                }
                system("cls");
                colony->displayInfo();
                cout << "\n";
                printMenu(menuItems, choice);
                needRefresh = false;
            }

            int key = _getch();

            if (key == 0 || key == 224) {
                key = _getch();
                switch (key) {
                case 72:
                    choice--;
                    if (choice < 0) choice = menuItems.size() - 1;
                    needRefresh = true;
                    break;
                case 80:
                    choice++;
                    if (choice >= menuItems.size()) choice = 0;
                    needRefresh = true;
                    break;
                }
            }
            else if (key == 13) {
                switch (choice) {
                case 0:
                    colony->consumeResources();
                    colony->produceResources();
                    colony->gainPopulation(colony->calculatePopulationGrowth());
                    currentSector->triggerRandomEvent();
                    dayCounter++;
                    currentSector->processExpeditions();
                    cout << "\nНажмите любую клавишу...";
                    _getch();
                    needRefresh = true;
                    break;
                case 1:
                    colony->getStorage()->displayContents();
                    cout << "\nНажмите любую клавишу...";
                    _getch();
                    needRefresh = true;
                    break;
                case 2:
                    showResearchMenu();
                    needRefresh = true;
                    break;
                case 3:
                    showExpeditionMenu();
                    needRefresh = true;
                    break;
                case 4:
                    showConstructionMenu();
                    needRefresh = true;
                    break;
                case 5:
                    showMoveMenu();
                    needRefresh = true;
                    break;
                case 6:
                    saveGame();
                    return;
                }
            }
            else if (key == 'q') break;
        }
    }
    int getDangerLevel() const {
        return dangerLevel;
    }
    ~SpaceSector() {
        for (Expedition* exp : expeditions) delete exp;
        for (SpaceEvent* eve : possibleEvents) delete eve;
    }
};

void Tech::use(Colony* colony) {
    if (bonusType == "production_multiplier") {
        colony->addProductionMultiplier(bonusValue);
        cout << "Производство увеличено в " << bonusValue << " раз!\n";
    }
    else if (bonusType == "food_bonus") {
        colony->addFoodProduction(bonusValue);
        cout << "Ежедневное производство еды +" << bonusValue << "\n";
    }
    else if (bonusType == "minerals_bonus") {
        colony->addMineralsProduction(bonusValue);
        cout << "Ежедневное производство минералов +" << bonusValue << "\n";
    }
    else if (bonusType == "energy_bonus") {
        colony->addEnergyProduction(bonusValue);
        cout << "Ежедневное производство энергии +" << bonusValue << "\n";
    }
    else if (bonusType == "consumption_reduction") {
        colony->addConsumptionReduction(bonusValue);
        cout << "Потребление ресурсов снижено на " << (bonusValue * 100) << "%\n";
    }
    else if (bonusType == "defense_bonus") {
        colony->addDefenseBonus(static_cast<int>(bonusValue));
        cout << "Защита колонии +" << bonusValue << "\n";
    }
    else if (bonusType == "morale_bonus") {
        colony->addMoraleBonus(static_cast<int>(bonusValue));
        cout << "Мораль растет быстрее\n";
    }
    else if (bonusType == "population_growth") {
        colony->addPopulationGrowth(static_cast<int>(bonusValue));
        cout << "Ежедневный прирост населения +" << bonusValue << "\n";
    }
    else if (bonusType == "housing_bonus") {
        colony->addHousing(bonusValue);
        cout << "Вместимость колонии +" << bonusValue << "\n";
    }
    else if (bonusType == "research_multiplier") {
        colony->addResearchMulti(bonusValue);
        cout << "Увеличено получение очков исследования +" << bonusValue << "\n";
    }
    else if (bonusType == "expedition_duration") {
        colony->addExpeditionDurationBonus(static_cast<int>(bonusValue));
        cout << "Длительность экспедиций уменьшена на " << (-bonusValue) << " день(дня)\n";
    }
    else {
        cout << "Неизвестный тип бонуса: " << bonusType << "\n";
    }
    colony->addActiveTechBonus(this->getName());
}
void SpaceEvent::resolveEvent(Colony* colony) {
    cout << "\n=== СОБЫТИЕ: " << eventName << " ===\n";
    cout << "Вы получаете награду:\n";
    cout << "Еда: +" << rewadrsResources[0] << "\n";
    cout << "Энергия: +" << rewadrsResources[1] << "\n";
    cout << "Минералы: +" << rewadrsResources[2] << "\n";

    colony->addFood(rewadrsResources[0]);
    colony->addEnergy(rewadrsResources[1]);
    colony->addMinerals(rewadrsResources[2]);
    specialConsequence(colony);
}

Expedition::Expedition(string name, int reqCrew, int dur, SpaceSector* sector, map<Artifact*, int> artReward, map<int, int> resReward, map<string, int> pReward_Artifact_names) :
    expeditionName(name), requiredCrew(reqCrew), duration(dur), targetSector(sector), Reward_Artifact(artReward), Reward_Resource(resReward), Reward_Artifact_names{ pReward_Artifact_names } {
    status = ExpeditionStatus::PLANNING;
    duration = dur + targetSector->getColony()->getExpeditionDurationBonus() - targetSector->getColony()->getExpeditionSpeedBonus();
    if (duration < 1) duration = 1;
}

bool Expedition::launchExpedition(SpaceSector* sector, Colony* colony) {
    if (colony->getPopulation() / 2 < requiredCrew || colony->getPopulation() - requiredCrew < 10) {
        cout << "Нельзя отправиться в экспедицию, на колонии недостаточно человек" << endl;
        return false;
    }
    colony->setPopulation(colony->getPopulation() - requiredCrew);
    status = ExpeditionStatus::IN_PROGRESS;
    return true;
}

void Expedition::completeExpedition(SpaceSector* sector, Colony* colony) {
    int extraCrew = requiredCrew - 5;
    if (extraCrew < 0) extraCrew = 0;
    int completeChance = rand() % 100 + extraCrew * 5 - sector->getDangerLevel() * 3;
    if (completeChance > 95) completeChance = 95;
    if (completeChance < 0) completeChance = 0;
    if (completeChance > 50) {
        colony->setPopulation(colony->getPopulation() + requiredCrew);
        colony->addFood(Reward_Resource[static_cast<int>(ResourceType::FOOD)]);
        colony->addEnergy(Reward_Resource[static_cast<int>(ResourceType::ENERGY)]);
        colony->addMinerals(Reward_Resource[static_cast<int>(ResourceType::MINERALS)]);
        colony->addFuel(Reward_Resource[static_cast<int>(ResourceType::FUEL)]);
        status = ExpeditionStatus::COMPLETED;
        cout << "===ЭКСПЕДИЦИЯ ПРОШЛА УСПЕШНО===\n" << "Получены следующие награды\n" << "Еда: " << Reward_Resource[static_cast<int>(ResourceType::FOOD)]
            << "\nЭнергия: " << Reward_Resource[static_cast<int>(ResourceType::ENERGY)] << "\nМинералы: " << Reward_Resource[static_cast<int>(ResourceType::MINERALS)] << "\nТопливо: "
            << Reward_Resource[static_cast<int>(ResourceType::FUEL)];
        for (auto& pair : Reward_Artifact) {
            if (pair.second >= rand() % 100 + 1) {
                colony->getStorage()->addArtifact(pair.first);
                cout << "\nАртефакт: " << pair.first->getName();
            }
        }
        cout << "\nНажмите любую клавишу...";
        _getch();
    }
    else {
        status = ExpeditionStatus::FAILED;
        cout << "===ЭКСПЕДИЦИЯ ПРОВАЛЕНА===\n" << "Потеряно колонистов: " << requiredCrew << endl;
        cout << "Нажмите любую клавишу...";
        _getch();
    }
}

int main() {
    srand(time(NULL));
    setlocale(LC_ALL, "Ru");
    setlocale(LC_NUMERIC, "C");

    ResearchLab* lab = new ResearchLab();
    Colony* colony = new Colony("Новая надежда", lab);
    SpaceSector* sector0 = new SpaceSector(0, 0, "Орбита планеты", "Безопасная зона вокруг колонии. Здесь редко случаются опасные события, но и ресурсов немного.");
    SpaceSector* sector1 = new SpaceSector(1, 3, "Пояс астероидов", "Огромное скопление камней и минералов.Опасно, но богато ресурсами.");
    SpaceSector* sector2 = new SpaceSector(2, 5, "Туманность", "Газовое облако, скрывающее древние артефакты. Навигация затруднена.");
    SpaceSector* sector3 = new SpaceSector(3, 7, "Территория пришельцев", "Земли, контролируемые инопланетными расами. Очень опасно!");
    sector0->getSectors().push_back(sector1);
    sector0->getSectors().push_back(sector2);
    sector0->getSectors().push_back(sector3);

    sector1->getSectors().push_back(sector0);
    sector1->getSectors().push_back(sector2);
    sector1->getSectors().push_back(sector3);

    sector2->getSectors().push_back(sector0);
    sector2->getSectors().push_back(sector1);
    sector2->getSectors().push_back(sector3);

    sector3->getSectors().push_back(sector0);
    sector3->getSectors().push_back(sector1);
    sector3->getSectors().push_back(sector2);

    sector0->setCurrentSector(sector0);

    MeteorShower* meteor = new MeteorShower("Метеоритный дождь", 2, 0, 0, 0, 30, 0, lab);
    AbandonedShip* ship = new AbandonedShip("Заброшенный корабль", 2, 10, 50, 30, 20, 1, lab);
    EnergyStorm* storm = new EnergyStorm("Энергетический шторм", 3, 0, 0, 0, 0, 0, lab);
    AncientArtifact* artifact = new AncientArtifact("Древний артефакт", 3, 0, 0, 0, 0, 0, lab);
    GhostShip* ghost = new GhostShip("Призрачный корабль", 3, 0, 0, 0, 0, 0, lab);
    AggressivePatrol* patrol = new AggressivePatrol("Агрессивный патруль", 4, 0, 0, 0, 0, 0, lab);
    DiplomaticMission* diplomacy = new DiplomaticMission("Дипломатическая миссия", 3, 0, 0, 0, 0, 0, lab);
    AncientRelic* relic = new AncientRelic("Реликт древних", 5, 0, 0, 0, 0, 0, lab);
    WanderingTrader* trader = new WanderingTrader("Пролетающий торговец", 1, 0, 0, 0, 0, 0, lab);
    Refugees* refugees = new Refugees("Помощь беженцам", 1, 0, 0, 0, 0, 0, lab);
    Scientists* scientists = new Scientists("Полевой лагерь учёных", 1, 0, 0, 0, 0, 0, lab);

    sector0->setColony(colony);
    sector1->setColony(colony);
    sector2->setColony(colony);
    sector3->setColony(colony);

    sector0->addEvent(ship);
    sector0->addEvent(trader);
    sector0->addEvent(refugees);
    sector0->addEvent(scientists);
    sector1->addEvent(ship);
    sector1->addEvent(meteor);
    sector2->addEvent(storm);
    sector2->addEvent(artifact);
    sector2->addEvent(ghost);
    sector3->addEvent(patrol);
    sector3->addEvent(diplomacy);
    sector3->addEvent(relic);

    int loadedSectorId = sector0->loadGame();
    if (loadedSectorId == -1) {
        vector<string> emptyReqs;
        vector<string> solarReqs = { "Солнечные панели" };
        vector<string> geneticReqs = { "Генная инженерия" };
        vector<string> quantumReqs = { "Квантовые щиты" };
        vector<string> hydroponicsReqs = { "Гидропоника" };
        vector<string> nanoReqs = { "Нано-ремонт" };
        vector<string> elevatorReqs = { "Космический лифт" };
        vector<string> superconductorsReqs = { "Сверхпроводники" };
        vector<string> cryoReqs = { "Генная инженерия" };
        vector<string> nuclearReqs = { "Солнечные панели", "Сверхпроводники" };
        vector<string> plasmaReqs = { "Квантовые щиты" };
        vector<string> terraformingReqs = { "Генная инженерия" };
        vector<string> roboticFarmReqs = { "Гидропоника" };
        vector<string> fusionReqs = { "Ядерный реактор" };
        vector<string> nanobotReqs = { "Нано-ремонт", "Генная инженерия" };
        vector<string> expeditionCorpsReqs = { "Космический лифт" };
        vector<string> quantumComputerReqs = { "Сверхпроводники" };

        Tech* solarPanels = new Tech(
            "Солнечные панели",
            "Увеличивают производство энергии",
            1, false, 100, emptyReqs, "energy_bonus", 20.0f
        );

        Tech* geneticEngineering = new Tech(
            "Генная инженерия",
            "Ускоряет рост населения",
            2, false, 120, emptyReqs, "population_growth", 2.0f
        );

        Tech* quantumShields = new Tech(
            "Квантовые щиты",
            "Улучшает защиту колонии",
            2, false, 150, emptyReqs, "defense_bonus", 10.0f
        );

        Tech* automatedMines = new Tech(
            "Автоматизированные шахты",
            "Роботизированная добыча минералов",
            1, false, 100, emptyReqs, "minerals_bonus", 10.0f
        );

        Tech* hydroponics = new Tech(
            "Гидропоника",
            "Эффективное выращивание еды без почвы",
            1, false, 100, emptyReqs, "food_bonus", 10.0f
        );

        Tech* nanoRepair = new Tech(
            "Нано-ремонт",
            "Самовосстанавливающиеся структуры",
            1, false, 80, emptyReqs, "defense_bonus", 5.0f
        );

        Tech* spaceElevator = new Tech(
            "Космический лифт",
            "Облегчает запуск экспедиций",
            2, false, 120, emptyReqs, "expedition_duration", -1.0f
        );

        Tech* solarFarms = new Tech(
            "Солнечные фермы",
            "Расширенные солнечные батареи",
            2, false, 100, solarReqs, "energy_bonus", 10.0f
        );

        Tech* superconductors = new Tech(
            "Сверхпроводники",
            "Энергоэффективные материалы",
            2, false, 140, solarReqs, "consumption_reduction", 0.15f
        );

        Tech* cryoFreeze = new Tech(
            "Криогенная заморозка",
            "Сохранение населения при катастрофах",
            3, false, 150, geneticReqs, "population_growth", 5.0f
        );

        Tech* nuclearReactor = new Tech(
            "Ядерный реактор",
            "Мощный источник энергии",
            4, false, 180, nuclearReqs, "energy_bonus", 30.0f
        );

        Tech* plasmaCannons = new Tech(
            "Плазменные пушки",
            "Оборона от врагов",
            4, false, 160, quantumReqs, "defense_bonus", 15.0f
        );

        Tech* terraforming = new Tech(
            "Терраформирование",
            "Улучшает условия жизни",
            5, false, 250, terraformingReqs, "population_growth", 5.0f
        );

        Tech* roboticFarms = new Tech(
            "Роботизированные фермы",
            "Автоматическое производство еды",
            2, false, 110, hydroponicsReqs, "food_bonus", 15.0f
        );

        Tech* fusionReactor = new Tech(
            "Термоядерный реактор",
            "Безопасная энергия",
            3, false, 160, fusionReqs, "energy_bonus", 25.0f
        );

        Tech* nanobots = new Tech(
            "Наноботы",
            "Ускоренное восстановление",
            2, false, 90, nanobotReqs, "defense_bonus", 10.0f
        );

        Tech* expeditionCorps = new Tech(
            "Экспедиционный корпус",
            "Оптимизация экспедиций",
            3, false, 130, elevatorReqs, "expedition_duration", -1.0f
        );

        Tech* quantumComputer = new Tech(
            "Квантовый компьютер",
            "Ускорение исследований",
            4, false, 200, quantumComputerReqs, "research_multiplier", 0.5f
        );

        lab->addTechForResearch(solarPanels);
        lab->addTechForResearch(geneticEngineering);
        lab->addTechForResearch(quantumShields);
        lab->addTechForResearch(automatedMines);
        lab->addTechForResearch(hydroponics);
        lab->addTechForResearch(nanoRepair);
        lab->addTechForResearch(spaceElevator);
        lab->addTechForResearch(solarFarms);
        lab->addTechForResearch(superconductors);
        lab->addTechForResearch(cryoFreeze);
        lab->addTechForResearch(nuclearReactor);
        lab->addTechForResearch(plasmaCannons);
        lab->addTechForResearch(terraforming);
        lab->addTechForResearch(roboticFarms);
        lab->addTechForResearch(fusionReactor);
        lab->addTechForResearch(nanobots);
        lab->addTechForResearch(expeditionCorps);
        lab->addTechForResearch(quantumComputer);
    }
    else {
        SpaceSector* loadedSector = sector0->getSectorById(loadedSectorId);
        if (loadedSector) {
            sector0->setCurrentSector(loadedSector);
        }
    }


    sector0->runGameLoop();

    delete colony;
    delete lab;
    delete sector0;

    return 0;
}
