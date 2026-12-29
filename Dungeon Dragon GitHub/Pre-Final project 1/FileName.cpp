#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char name[50];
    int score;
} PlayerRecord;
typedef struct {
    char name[30];
    int hp;
    int max_hp;
    int max_damage;
} Monster;
//  Bubble Sort: Sorts leaderboard records from highest to lowest score
void bubbleSortRecords(PlayerRecord* records, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (records[j].score < records[j + 1].score) {
                PlayerRecord temp = records[j];
                records[j] = records[j + 1];
                records[j + 1] = temp;
            }
        }
    }
}
//  View Leaderboard: Memory Allocation dynamic RAM, reads text file data, sorts, and prints
void viewLeaderboard() {
    FILE* file = fopen("leaderboard.txt", "r");
    if (!file) {
        printf("\nThe leaderboard is currently empty. Go set a high score!\n");
        return;
    }
    int count = 0;
    char ch;
    while ((ch = fgetc(file)) != EOF) {
        if (ch == '\n') count++;
    }
    rewind(file);

    if (count == 0) {
        printf("\nNo entries in the leaderboard file yet.\n");
        fclose(file);
        return;
    }
    PlayerRecord* records = (PlayerRecord*)malloc(count * sizeof(PlayerRecord));
    for (int i = 0; i < count; i++) {
        fscanf(file, " %[^,],%d\n", records[i].name, &records[i].score);
    }
    fclose(file);
    bubbleSortRecords(records, count);
    printf("\n LEADERBOARD \n");
    for (int i = 0; i < count; i++) {
        printf("%d. %-20s Score: %d\n", i + 1, records[i].name, records[i].score);
    }
    printf("\n");
    free(records); // Clean up allocated heap memory
}
//  Save Record: Appends names and numerical scores to disk file
void saveRecord(const char* name, int score) {
    FILE* file = fopen("leaderboard.txt", "a");
    if (file) {
        fprintf(file, "%s,%d\n", name, score);
        fclose(file);
    } 
    printf("Your score has been registered to leaderboard.txt!\n");
}
//  Core Gameplay Loop
void playGame(const char* playerName) {
    int playerHP = 100, playerMaxHP = 100, playerDamage = 15, potions = 2, gold = 0, score = 0, roundNum = 1;
    int weaponTier = 1, armorTier = 0, armorRoundsLeft = 0;
    printf("\n* %s enters the dark dungeon armed with an Iron Sword! *\n", playerName);
    while (playerHP > 0) {
        Monster currentMonster;
        int isBossRound = (roundNum % 3 == 0);
        // Setup stats for normal monsters or the unique scaling dragon boss
        if (isBossRound) {
            strcpy(currentMonster.name, "Dungeon Dragon");
            currentMonster.max_hp = 45 + (roundNum * 8);
            currentMonster.max_damage = 10 + roundNum;
        }
        else {
            int mType = (rand() % 3);
            if (mType == 0) {
                strcpy(currentMonster.name, "Sewer Rat");
                currentMonster.max_hp = 12 + (roundNum * 2);
                currentMonster.max_damage = 2 + (roundNum / 2);
            }
            else if (mType == 1) {
                strcpy(currentMonster.name, "Goblin Raider");
                currentMonster.max_hp = 18 + (roundNum * 3);
                currentMonster.max_damage = 4 + (roundNum / 2);
            }
            else {
                strcpy(currentMonster.name, "Skeleton Warrior");
                currentMonster.max_hp = 25 + (roundNum * 4);
                currentMonster.max_damage = 6 + (roundNum / 2);
            }
        }
        currentMonster.hp = currentMonster.max_hp;
        printf("ROUND %d: A wild [%s] appears!\n", roundNum, currentMonster.name);
        // Individual turn battle loop
        while (currentMonster.hp > 0 && playerHP > 0) {
            char wName[40], aName[30];
            strcpy(wName, (weaponTier == 1) ? "Iron Sword" :
                (weaponTier == 2) ? "Big Sword (+15 DMG)" : "Dragon Slayer Greatsword (+35 DMG)");

            if (armorTier == 0 || armorRoundsLeft <= 0)
                strcpy(aName, "None");
            else
                sprintf(aName, "%s Armor (%d Rnds)", (armorTier == 1) ? "Iron" :
                    (armorTier == 2) ? "Gold" : "Diamond", armorRoundsLeft);

            printf("\nYour HP: %d/%d | Potions: %d | Gold: %d\nWeapon: %s | Armor: %s\n%s HP: %d/%d\n1. Attack\n2. Drink Potion (+30 HP)\n3. Enter Armory Shop\nChoose action: ", playerHP, playerMaxHP, potions, gold, wName, aName, currentMonster.name, currentMonster.hp, currentMonster.max_hp);

            int action;
            scanf("%d", &action);

            if (action == 1) {
                int dmg = (rand() % playerDamage) + 5;
                currentMonster.hp -= dmg;
                printf("You slash the %s for %d damage!\n", currentMonster.name, dmg);
            }
            else if (action == 2) {
                if (potions > 0) {
                    potions--;
                    playerHP = playerHP + 30;
                    if (playerHP > playerMaxHP) {
                        playerHP = playerMaxHP;
                    }
                    printf("You drank a potion! HP is now %d.\n", playerHP);
                }
                else {
                    printf("No potions left! Turn lost!\n");
                }
            }
            else if (action == 3) {
                int shopOpen = 1;
                while (shopOpen) {
                    printf(" ARMORY SHOP (Gold: %d)\n1. Weapons\n2. Armor\n3. Buy Potion (10 Gold)\n4. Leave Shop & Return to Fight\nChoice: ", gold);
                    int cat; scanf("%d", &cat);
                    if (cat == 1) {
                        if (weaponTier == 1)
                            printf("1. Big Sword (+15 DMG) - 15 Gold\n");
                        else if (weaponTier == 2)
                            printf("1. Dragon Slayer Greatsword (+35 DMG) - 40 Gold\n");
                        else
                            printf("Weapons fully upgraded!\n");

                        printf("2. Return to Shop Menu\n");
                        printf("Choice:");
                        int wCh;
                        scanf("%d", &wCh);
                        if (wCh == 1) {
                            if (weaponTier == 1) {
                                if (gold >= 15) {
                                    gold -= 15; playerDamage += 15; weaponTier = 2;
                                    printf("Bought Big Sword!\n");
                                }
                                else { printf(" Insufficient gold!\n"); }
                            }
                            else if (weaponTier == 2) {
                                if (gold >= 40) {
                                    gold -= 40; playerDamage += 20; weaponTier = 3;
                                    printf("Bought Dragon Slayer!\n");
                                }
                                else { printf(" Insufficient gold!\n"); }
                            }
                        }
                    }
                    else if (cat == 2) {
                        printf("1. Iron Armor (15%% Blocks) - 15 Gold\n2. Gold Armor (30%% Blocks) - 25 Gold\n3. Diamond Armor (50%% Blocks) - 45 Gold\n4. Return to Shop Menu\nChoice: ");
                        int aCh;
                        scanf("%d", &aCh);
                        if (aCh == 1) {
                            if (gold >= 15) {
                                gold -= 15; armorTier = 1; armorRoundsLeft = 2;
                                printf("Bought Iron Armor!\n");
                            }
                            else { printf(" Insufficient gold!\n"); }
                        }
                        else if (aCh == 2) {
                            if (gold >= 25) {
                                gold -= 25; armorTier = 2; armorRoundsLeft = 3;
                                printf("Bought Gold Armor!\n");
                            }
                            else { printf(" Insufficient gold!\n"); }
                        }
                        else if (aCh == 3) {
                            if (gold >= 45) {
                                gold -= 45; armorTier = 3; armorRoundsLeft = 4;
                                printf("Bought Diamond Armor!\n");
                            }
                            else { printf(" Insufficient gold!\n"); }
                        }
                    }
                    else if (cat == 3) {
                        if (gold >= 10) {
                            gold -= 10;
                            potions++;
                            printf("Bought a Potion!\n");
                        }
                        else printf(" Insufficient gold!\n");
                    }
                    else if (cat == 4) {
                        shopOpen = 0;
                    }
                }
                continue; // Skips monster counterattack when leaving the shop interface
            }

            // Monster turn
            if (currentMonster.hp > 0) {
                int rawDmg = (rand() % currentMonster.max_damage) + 2,
                    finalDmg = rawDmg;
                if (armorTier > 0 && armorRoundsLeft > 0) {
                    double red = (armorTier == 1) ? 0.15 : (armorTier == 2) ? 0.30 : 0.50;
                    finalDmg = (int)(rawDmg * (1.0 - red));
                    if (finalDmg < 1)
                        finalDmg = 1;
                    printf("[ARMOR] Absorbed %d damage!\n", rawDmg - finalDmg);
                }
                playerHP -= finalDmg;
                printf("The %s hits you for %d damage!\n", currentMonster.name, finalDmg);
            }
        }

        // Post-round handling and armor status point reduction calculations
        if (playerHP <= 0) {
            printf("\n[DEFEAT] You were killed by %s!\nFinal Score: %d\n", currentMonster.name, score);
            saveRecord(playerName, score);
        }
        else {
            printf("\n[VICTORY] Defeated %s!\n", currentMonster.name);
            if (armorTier > 0 && armorRoundsLeft > 0) {
                if (isBossRound) {
                    armorRoundsLeft = 0;
                    printf(" Dragon destroyed your armor!\n");
                }
                else if (--armorRoundsLeft <= 0) {
                    printf("Armor broke down!\n");
                    armorTier = 0;
                }
            }
            int gEarned = (rand() % 15) + 12;
            gold += gEarned;
            score += roundNum * 10;
            printf("Earned +1 Potion, +%d Gold, and +%d points!\n", gEarned, roundNum * 10);
            potions++;
            roundNum++;
        }
    }
}
//  Search Player: Sequential file scanner (Linear search algorithm)
void searchPlayer() {
    FILE* file = fopen("leaderboard.txt", "r");
    if (!file) {
        printf("\nNo records available to search.\n");
        return;
    }
    char sName[50], cName[50];
    printf("\nEnter player name: ");
    scanf(" %[^\n]s", sName);
    int cScore, found = 0, hScore = -1;
    while (fscanf(file, " %[^,],%d\n", cName, &cScore) != EOF) {
        if (_stricmp(cName, sName) == 0) {
            found = 1;
            if (cScore > hScore)
                hScore = cScore;
        }
    }
    fclose(file);
    if (found)
        printf("\n[FOUND] %s Personal Best score: %d\n", sName, hScore);
    else
        printf("\n[NOT FOUND] %s not found.\n", sName);
}

// Main operational function 
int main() {
    srand((unsigned int)time(NULL));
    char pName[50];
    int choice;
    printf("WELCOME TO THE RPG DUNGEON CRAWLER\n\n");
    printf("Enter Hero's name:");
    rewind(stdin);
    scanf(" %[^\n]s", pName);
    while (1) {
        printf("\nMENU \n1. Play\n2. Leaderboard\n3. Search Score\n4. Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) break;
        if (choice == 1)
            playGame(pName);
        else if (choice == 2)
            viewLeaderboard();
        else if (choice == 3)
            searchPlayer();
        else if (choice == 4) {
            printf("Goodbye, %s!\n", pName);
            break;
        }
        else
            printf("Invalid choice.\n");
    }
    return 0;
}