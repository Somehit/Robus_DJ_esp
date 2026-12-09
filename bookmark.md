Mega (Robus_DJ)
- Constantes de pins pour la liaison : aucune, Serial3 est fixe.
- Son init de liaison : une ligne, Serial3.begin(VITESSE_UART).
- Sa file : un tampon circulaire, puisque la Mega n'a pas FreeRTOS.

Manette (Robus_DJ_telecommande)
- Constantes : les 15 pins de mon message précédent, plus MAC_ROBOT (l'adresse de l'ESP du robot).
- boutonsInit() : les pinMode(..., INPUT_PULLUP).
- lcdInit() : démarrer le LCD avec ses 6 pins.
- radioInit() : le même que celui du robot, mais avec MAC_ROBOT comme correspondant.

Ordre conseillé pour tester

1. Récupérer l'adresse MAC des deux ESP.
2. liaisonMegaInit seul : envoyer un octet (42) à la Mega et l'afficher de son côté.
3. radioInit sur les deux ESP : envoyer une struct depuis la manette et l'afficher sur le robot.
4. Brancher les deux ensemble : ce qui arrive par radio repart vers la Mega.
