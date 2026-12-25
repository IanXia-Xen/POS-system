# DragonEndPOS
DragonEndPOS is a Qt and C++ desktop point of sale application put together using Qt Widgets and qmake 
The current codebase is a protype that includes a login screen, a customer ordering flow, and a kitchen staff queue for viewing and completing pending orders

## Installation, Build, and Launch Instructions
Extract all the files. Open the `./DragonEndPOS/DragonEndPOS.pro` file in QT creator. Press the `Compile` button to build, then the `Run` button to run the program.

## Default test users
The application creates 11 default users in `storagemanagerdummy.cpp` on start up --> login is currently username based only as per specs

| Role | Name | Username |
| --- | --- | --- |
| Customer | Michael | iammichael |
| Customer | eric | dontdoxme |
| Customer | vonas | indiana_vones |
| Customer | Mr moneybags | moneybagsmcgee |
| Customer | timmy | little timmy |
| Kitchen staff | Gorden | chef Gorden |
| Kitchen staff | remmy | notarat4 |
| Cashier | beaveson | onemmoreday |
| Cashier | Zeus | God of thunder |
| Manager | sam altman | Destroyer of worlds |
| Administrator | harold the hare | num1racer |

## Example application flows

### Place an order as a customer
1. Launch application and enter a customer username from the table above (ie. `iammichael`) --> No password is required as per specs
2. Browse menu and select **Add** for the items you want
3. Optionally apply loyalty points or account credit, then select **Place Order** --> if there's certain anomalies like using too many points that the store owes you money or you don't have enough points, you won't be allowed to change the order and will have to change the values
4. After a successful order, the customer page should show the updated order history and the order should be added to the kitchen queue 

### Complete the order as kitchen staff
1. Log out of the customer account
2. Log in using a kitchen-staff username (ie. `notarat4`)
3. Find the customer's order in the order queue and open **Details** to review it
4. Select order and choose **Complete Order** --> The order should then be marked as complete

## Known incomplete or partially implemented features
- Dates are not stored in the correct format
- Cashiers cannot view order details beyond order number
- When closing the app, if the `x` button in the corner is pressed when on the customer page (i.e. not logged out), the app hangs. If this happens, press the red square button in qt creator to stop it, or you will get a `text file busy` error

##  database setup.
We used option A, on launch the program will copy a basic database from the zip and use that as the database in the build file, if there isn't one already. if you delete the database in the file it will just reset the data. 

you do not need to do anything for the database it will just work!



