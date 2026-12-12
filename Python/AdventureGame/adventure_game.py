import time
import random
import sys
import os
import subprocess

player_name = input("Please enter your name: ")
player_score = 0


def print_pause(str1):  # This function prints string by pause for two seconds
    print(str1)
    time.sleep(2)


def exit_from_game():  # This function stops the game
    print("See You " + str(player_name))
    time.sleep(0.6)
    sys.exit()


def Restart_the_game():  # This function restarts the game
    print("restarting the game...")
    subprocess.call([sys.executable, os.path.realpath(__file__)]
                    + sys.argv[1:])


stick_color = ["red", "blue", "black", "rose", "white"]
amazing_stick_color = random.choice(stick_color)
print_pause("----------Welcome " + player_name +
            " to Adventure_game----------")
print("score: " + str(player_score))
print_pause(
    "You find yourself standing in a very "
    "dark deserted place in front of an abandoned palace"
)
print_pause(
    "And behind you is a scary forest and your "
    "car is empty of gas and you only have a lamp"
)
print_pause("And you have a" + amazing_stick_color +
            "wooden stick;You have two choice")
choice_input1 = input(
    """1- Entering the abandoned palace
2- Enter the scary forest
Select by entering 1 or 2 : """
)
while choice_input1 not in ["1", "2"]:
    print("-------Enter 1 or 2-------")
    choice_input1 = input(
        """1- Entering the abandoned palace
2- Enter the scary forest
Select by entering 1 or 2 : """
    )
else:
    if choice_input1 == "1":
        print("score: " + str(player_score))

        def the_abandoned_palace():
            # This function plays the scenario of the abandoned palace
            print_pause(
                "When you entered the abandoned palace there were two stairs "
                "and you have to choose between climbing ladder 1 or ladder 2"
            )
            choice_input2 = input(
                """1- climbing ladder 1
2- climbing ladder 2
Select by entering 1 or 2 : """
            )
            while choice_input2 not in ["1", "2"]:
                print("-------Enter 1 or 2-------")
                choice_input2 = input(
                    """1- climbing ladder 1
2- climbing ladder 2
Select by entering 1 or 2 : """
                )
            else:
                if choice_input2 == "1":
                    player_score = 0
                    print("score: " + str(player_score))
                    print_pause(
                        "You climbed the stairs but when you arrived you "
                        "heard a scary voice then you see a scary vampire"
                    )
                    print_pause(
                        "Now you are very terrified so you have to act very "
                        "quickly and you only have three choices"
                    )
                    choice_input3 = input(
                        """1- Use wooden sticks to defend yourself
2- Use the flashlight to defend yourself
Select by entering 1 or 2 : """
                    )
                    while choice_input3 not in ["1", "2"]:
                        print("-------Enter 1 or 2-------")
                        choice_input3 = input(
                            """1- Use wooden stick to defend yourself
2- Use the flashlight to defend yourself
Select by entering 1 or 2 : """
                        )
                    else:
                        print("score: " + str(player_score))
                        if choice_input3 == "1":
                            print_pause(
                                "The wooden stick is broken and "
                                "the vampire kill you"
                            )
                            print_pause("--------YOU LOSE--------")
                            print_pause("--do you want to replay--")
                            choice_input4 = input("Enter y to "
                                                  "reply or n to exit :")
                            while choice_input4 not in ["y", "n"]:
                                choice_input4 = input(
                                    "Enter y to reply or n to exit :"
                                )
                            else:
                                if choice_input4 == "n":
                                    exit_from_game()
                                elif choice_input4 == "y":
                                    Restart_the_game()
                        elif choice_input3 == "2":
                            print_pause(
                                "You point the flashlight at the vampire,"
                                " the light burns his face and runs away"
                            )
                            player_score = +50
                            print("score: " + str(player_score))
                            print_pause(
                                "Congratulations, you scared the vampire, "
                                "your score has increased to "
                                + str(player_score)
                            )
                            print_pause(
                                "After the vampire escaped, you "
                                "kept searching and found two rooms"
                            )
                            print_pause("you have to choose a room to enter")
                            choice_input5 = input(
                                """1-Enter room 1
2-Enter room 2
Select by entering 1 or 2: """
                            )
                            while choice_input5 not in ["1", "2"]:
                                print("-------Enter 1 or 2-------")
                                choice_input5 = input(
                                    """1-Enter room 1
2-Enter room 2
Select by entering 1 or 2: """
                                )
                            else:
                                if choice_input5 == "1":
                                    player_score = 50
                                    print("score: " + str(player_score))
                                    print_pause(
                                        "When you entered the first "
                                        "room your lamp went out"
                                    )
                                    print_pause(
                                        "Then the vampire appeared "
                                        "again and attacked you"
                                    )
                                    print_pause(
                                        "You tried to push yourself with a "
                                        "wooden stick, but it broke, and the "
                                        "vampire killed you"
                                    )
                                    print_pause("--------YOU LOSE--------")
                                    print_pause("--do you want to replay--")
                                    choice_input6 = input(
                                        "Enter y to reply or n to exit :"
                                    )
                                    while choice_input6 not in ["y", "n"]:
                                        choice_input6 = input(
                                            "Enter y to reply or n to exit :"
                                        )
                                    else:
                                        if choice_input6 == "n":
                                            exit_from_game()
                                        elif choice_input6 == "y":
                                            Restart_the_game()
                                elif choice_input5 == "2":
                                    print("score: " + str(player_score))
                                    print_pause(
                                        "When you entered the first "
                                        "room your lamp went out"
                                    )
                                    print_pause(
                                        "But you find a torch stick, "
                                        "fuel and matches"
                                    )
                                    print_pause(
                                        "So you lit the torch stick and went "
                                        "out to get back to your car"
                                    )
                                    print_pause(
                                        "And fill the car with gas and run "
                                        "away from that terrifying place"
                                    )
                                    print_pause(
                                        "You went to the door of the palace "
                                        "and at that moment the vampire "
                                        "appeared again and attacked you"
                                    )
                                    print_pause(
                                        "but you used the burning stick to "
                                        "pay for yourself and burned "
                                        "the vampire"
                                    )
                                    player_score = +550
                                    print("score: " + str(player_score))
                                    print_pause(
                                        "Congratulations, you killed the vamp"
                                        "ire, your score has increased to "
                                        + str(player_score)
                                    )
                                    print_pause(
                                        "You went to your car and filled it "
                                        "with gas and then you got out of "
                                        "that place and went to your house"
                                    )
                                    print_pause("Congratulations, "
                                                "you're home safely.")
                                    player_score = +1050
                                    print("score: " + str(player_score))
                                    print(
                                        "Congratulations, you won and your "
                                        "points increased to "
                                        + str(player_score)
                                    )
                                    print("--------YOU WIN--------")
                                    print_pause("--do you want to replay--")
                                    choice_input7 = input(
                                        "Enter y to reply or n to exit :"
                                    )
                                    while choice_input7 not in ["y", "n"]:
                                        choice_input7 = input(
                                            "Enter y to reply or n to exit :"
                                        )
                                    else:
                                        if choice_input7 == "n":
                                            exit_from_game()
                                        elif choice_input7 == "y":
                                            Restart_the_game()
                if choice_input2 == "2":
                    print_pause(
                        "You started climbing the stairs while you were on "
                        "the stairs a part of the ladder was broken and "
                        "you fell and the lamp broke"
                    )
                    print_pause(
                        "And you heard a strange sound then a "
                        "vampire appeared and attacked you"
                    )
                    print_pause(
                        "And you tried to defend yourself with a wooden "
                        "stick but the stick broke and the vampire killed you"
                    )
                    print_pause("--------YOU LOSE--------")
                    print_pause("--do you want to replay--")
                    choice_input8 = input("Enter y to reply or n to exit :")
                    while choice_input8 not in ["y", "n"]:
                        choice_input8 = input(
                            "Enter y to reply or n to exit :"
                            )
                    else:
                        if choice_input8 == "n":
                            exit_from_game()
                        elif choice_input8 == "y":
                            Restart_the_game()
        the_abandoned_palace()
    if choice_input1 == "2":
        print("score: " + str(player_score))

        def the_scary_forst():
            # This function plays the scenario content of the scary forest
            animals = ["huge snake", "lion", "bear", "gorilla"]
            animals_choice = random.choice(animals)
            print_pause(
                "You walk in the forest and while "
                "walking you hear a strange sound"
            )
            print_pause("then you see a" + animals_choice +
                        " and it approaches you")
            print(
                "You have two choice,take the road or face the "
                + animals_choice
                + " with a wooden stick"
            )
            choice_input9 = input(
                """1- Taking the road
2- face the """
                + animals_choice
                + """ a wooden stick
Select by entering 1 or 2 : """
            )
            while choice_input9 not in ["1", "2"]:
                print("-------Enter 1 or 2-------")
                choice_input9 = input(
                    """1- Taking the road
2- face the """
                    + animals_choice
                    + """ a wooden stick
Select by entering 1 or 2 : """
                )
            else:
                player_score = 0
                print("score: " + str(player_score))
                if choice_input9 == "1":
                    print_pause(
                        "As you were walking in the road you "
                        "heard the sound of a wolf"
                    )
                    print_pause(
                        "Then I saw the wolf coming from far, and then he "
                        "came very close to you. You have to use a wooden "
                        "stick to defend yourself"
                    )
                    choice_input10 = input("enter 1 to use "
                                           "the wooden stick: ")
                    while choice_input10 not in ["1"]:
                        print("-------Enter 1-------")
                        choice_input10 = input("enter 1 to use "
                                               "the wooden stick: ")
                    else:
                        player_score = +50
                        print_pause(
                            "Excellent, the wolf has escaped, "
                            "and your points have increased to "
                            + str(player_score)
                        )
                        print("score: " + str(player_score))
                        print_pause(
                            "After a little walking,You found a bike, "
                            "and the good thing about it is that "
                            "bike is intact"
                        )
                        print_pause(
                            "You rode the bike and started driving "
                            "on the same road"
                        )
                        player_score = +200
                        print_pause(
                            "Your points have increased to "
                            + str(player_score)
                        )
                        print_pause("And while riding the bike you "
                                    "saw a man in a car")
                        print_pause(
                            "Will you call him and ride with him to get out "
                            "of the forest or continue the "
                            "road with a bicycle?"
                        )
                        choice_input11 = input(
                            """1-Call the man in the car and ride with him
2-Continue the road with a bicycle
Select by entering 1 or 2 : """
                        )
                        while choice_input11 not in ["1", "2"]:
                            print("-------Enter 1 or 2-------")
                            choice_input11 = input(
                                """1-Call the in the car and ride with him
2-Continue the road with a bicycle
Select by entering 1 or 2 : """
                            )
                        else:
                            if choice_input11 == "1":
                                print_pause(
                                    "You called the man and rode with him in "
                                    "the car and he was a nice man and he "
                                    "drove you home safely"
                                )
                                player_score = +700
                                print_pause(
                                    "Congratulations,your "
                                    "points have increased to "
                                    + str(player_score)
                                )
                                print("score: " + str(player_score))
                                print("--------YOU WIN--------")
                                print_pause("--do you want to replay--")
                                choice_input12 = input(
                                    "Enter y to reply or n to exit :"
                                )
                                while choice_input12 not in ["y", "n"]:
                                    choice_input12 = input(
                                        "Enter y to reply or n to exit :"
                                    )
                                else:
                                    if choice_input12 == "n":
                                        exit_from_game()
                                    elif choice_input12 == "y":
                                        Restart_the_game()
                            elif choice_input11 == "2":
                                animals2 = ["Wild cat", "wolf", "hyena"]
                                animals_choice2 = random.choice(animals2)
                                print_pause(
                                    "You completed the road by bike but "
                                    "after a while you got tired and "
                                    "sat down to rest"
                                )
                                print_pause(
                                    "but during rest a "
                                    + animals_choice2
                                    + " soaked on you"
                                )
                                print_pause(
                                    "And killed you and you will not be able "
                                    "to escape because you are very tired"
                                )
                                print_pause("--------YOU LOSE--------")
                                print_pause("--do you want to replay--")
                                choice_input13 = input(
                                    """Enter y to reply or n to exit :"""
                                )
                                while choice_input13 not in ["y", "n"]:
                                    choice_input13 = input(
                                        "Enter y to reply or n to exit :"
                                    )
                                else:
                                    if choice_input13 == "n":
                                        exit_from_game()
                                    elif choice_input13 == "y":
                                        Restart_the_game()
                elif choice_input9 == "2":
                    print_pause(
                        "The "
                        + animals_choice
                        + " was faster than you and you couldn't face "
                        "it then the snake killed you"
                    )
                    print_pause("--------YOU LOSE--------")
                    print_pause("--do you want to replay--")
                    choice_input14 = input("Enter y to reply or n to exit :")
                    while choice_input14 not in ["y", "n"]:
                        choice_input14 = input(
                         "Enter y to reply or n to exit :"
                        )
                    else:
                        if choice_input14 == "n":
                            exit_from_game()
                        elif choice_input14 == "y":
                            Restart_the_game()

        the_scary_forst()
