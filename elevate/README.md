<h2 p> Elevate </h2> </p>

<h6> <p align = center>Table of contents</h6> </p>
<h7> <p align = center>Summary</h7> </p>
<h7> <p align = center>Recursion</p></h7>
<h7> <p align = center>Brute Force</h7> </p>
<h7> <p align = center>Memoisation</p></h7>

<h2 p> Summary </h2> </p>
<p > The task at hand is a way to learn and test programming methods, such as recursion, brute force, memoization and dynamic programming, while creating an elevator driver to find the best possible stops. It is a way to see how many different ways there are to handle a problem and to find out which is the best. Between the methods used here, it would be wise to bet that the dp method will be the fastest approach.</p>

<h5><p>Small Note! There some issues with results in some methods, I have yet to counter the problem.</p></h5>

<h2><p>Recursion</p></h2>
<p > Recursion is a method of solving a computational problem where the solution depends on solutions to smaller instances of the same problem. Recursion solves such recursive problems by using functions that call themselves from within their own code. The given formula is based on recursion, that means building a function to test each combination by calling the function inside the itself. But, apart from the dest array used to store the destinations, no other array can be implemented in this method. This small detail creates some issues at firs regarding the speed in which the results are generated, but with a few changes it can work.</p>

<p>Initial and failed approach.</p>
<p>Since the formula on which this function was based on was given, the first thought that came to mind was to try and simpy replicate it. But obviously I was met with results that took over a minute to generate. Meanwhile, brute took less!</p>
<p>Some of the changes include: Changing the new cost, ONLY when it's better than the previous cost generated.</p>


<p>This method uses two functions based on the given formula and a few other additional functions that will be seen in the other methods' files. Such function is MaxFloor, used to find the biggest floor a passager is wishing to go.</p>

<h3><p>fw_R</p></h3>
<p> This is a function used in other methods as well, thus had to change the name fw -which is used in dp method- to fw_R, the R signifying recurse. The function's purpose is to find the walking distance depending on the floors on which the stops are made and return the total cost. Each time, it calculates the distance of one floor to the other two stops given and keeps the least distance of the two. This loop is continued until all floors have been gone through and the end cost is return, which is then chekced to see whether these two stops are ideal.</p>

<h3><p>M</p></h3>
<p>M is the function for M in the formula. Since, no additional arrays are allowed, apart from dest, the function is called inside a loop checking each floor. Once the function is called, with the parameters: numStops (numder of stops), j (current floor), numPeople (numder of people and dest (destination array), the first thing that is being checked is the number of stops that need to be made. This is also the base case. If numStops equals to zero, then the function returns cost. (fw_R is called and as a and b is given 0 and inf, that means that the cost will be the result of a - personfloor). Afterwards, uses a loop to recreate the formula given. Since the formula used 3 variables that need to be looped (i, j and k) and no array can be used, these 3 loops have been initialised in different functions of the code, One as seen is the loop in fw and anothe is the loop in M, while another is in the main part of the recurse function.</p>
<p>Once the loop has been completed, the end result is compared with the current minimum result. Whichever is less, it's the one being returned to the main body.</p>


<h2 p> Brute Force </h2> </p>
<p>NOTE: Slight miscaculations for test cases 5 and 6.</p>
<p> Brute force search or exhaustive search, also known as generate and test, is a very general problem-solving technique and algorithmic paradigm that consists of systematically checking all possible candidates for whether or not each candidate satisfies the problem's statement. From this quick explaination, it is safe to assume this method will be the slowest at generating the results, since it will be checking all possible combinations. It's also the easiest to understand because it will simply generate the combinations and then test which has the lowest cost.</p>
<p> The code for this method consist of various functions used to calculate how many combinations are there and then test which one is the "best" one. There are a total of three functions used:</p>

<h5><p>Initial and failed first approach.</p></h5>
<p> Originally, there two extra functions that utilised the C(n,r) formula in order to calculate how many possible combinations could be made. The result was then used -along with the number of stops- for the dimensions of an array where the combinations would be stored. Afterwards, two more functions would be used to test all the combinations and find the cost, store these into another array and then find the one with the least value. While this logic proved to work for the first test case, where the number of stops were two and the possible combinations were ten, when these numbersw increased the programme faced a dumped core due to malloc malfunction.</p>
<p>For this reason, I had to change my approach and instead of storing all the possible outcomes, I would merge the two functions generating and testing the combinations. The end result, is a function that generates the combinations, then calls another function to calculate the cost and determine if it's the smallest.</p>

<h3><p>Arrays</p></h3>
<p> There are some arrays used in the code. The functions related to the arrays' creation use malloc to dynammicly allocate memory. There were two functions that did this, prior to the changes mentioned above: one for 2D arrays and another on for 1D. There was also a function used to fill a 2D array with zeros to prevent the storing of "garbage" inside the array. The 2D array and dot filling functios has since been removed, since they're no longer used. </p>

<h3><p>Finding the best combo</p></h3>
<p> The new way of finding the best combination for the elevator requires the use of two functions: one to calculate the cost and one to generate the combinations. Instead of storing them in a 2D array (n * numStops) and then passing the array unto another function to check for the combo with the least cost, the combination is generated and checked. If it happens to have the smallest cost amongst all others, then it is kept.</p>

<h3><p>Calc</p></h3>
<p> This function is simply used to calculate the distance between stops and find the closest one, which equals to finding the least cost possible. The parameters passed in this function are: the two arrays, temp and dest. Temp is the array that now stores the combinations that are being generated. Instead of a 2D array being used and potentially being the root cause of a core abort, a 1D is used to store the stops combination. The other array, is again a 1D array that is being passed by the main elevate.c programme. Next we need the number og people in the elevator and the number of stops to be made.</p>
<p>First, the total distance variable is initialised. Then follows a nested loop that checks for no stops and afterwards proceeds with finding the closest floor to the destination at hand. Once it finds it, it adds the cost to the total ad returns the value to the function that called it: generate_comb</p>

<h5><p>Small note! There are some variables with names like: GammaJack Gazerbeam, ect., after the characters from different media. I usually try to have variables names related with their purpose to make it easier for the reader to understand the part of the code. I'm out of names to be frank. The variable named Lucy is in honour of my late cat that died earlier this weak.</p></h5>

<p> Generate_comb is a recursive function used to find the best combination with the least possible cost. While the first method in this exercise is recurse, in order to make sure brute checks every combination without knowing how many stops are each time, a recursive approach was needed. If all the tests had the same amount of stops, then a nested loop would do the job. In this case, though, it is different. Even prior to the 2D -> 1D array change, recursion was much needed. </p>

<p>The parameteres in this function are: three 1D array -temp and dest which were explained above- and best combo used to store the combination with the least cost. The variables numPeople and numStops used for the loops as such prior and two "new" variables, start and current. In the first calling og the function, these two varibales equal both to zero. Afterwards, when the function calls itself, it passes i+1 and current+1. This is to keep the loops going and make sure all the loops have been tried. Once all the combinations have been checked, the programme returns to the main brute body and prints the results</p>


<h2><p>Memoize</p></h2>

<p>NOTE: There are slight miscalculations for test cases 5, 6, and 7.</p>
<p>Memoization or memoisation is an optimization technique used primarily to speed up computer programs. It works by storing the results of expensive calls to pure functions, so that these results can be returned quickly should the same inputs occur again. As mentioned in the previous implementations, the code for this method consist of different functions -Some have already been used prior.</p>

<h3><p> Before explaning the part of the code where the calculations take place, there will be a brief description of the helper functions used for this method:</p></p></h3>

<h3><p>Make_Array</p></h3>
<p>There are two functions used to create arrays, one for a 2D array and another for a 1D array. Both use malloc.</p>

<h3><p>MaxFloor</p></h3>
<p>As told before, this function serves only to find the max floor a passager wants to go to.</p>

<h3><p>FillArray</p></h3>
<p>This function is used to fill an array prior to it's actuall use. Mostly used to prevent "garbage" from being stored inside the array.</p>

<h3><p>Calculations</p></h3>
<p>The two functions used in this part of the code are, again, fw and M. Due to naming issue when compiling, I've changed the names to fw_M and MM (The M stands for memoizarion).</p>
<h3><p>fw_M</p></h3>h
<p>As mentioned in recurse, this is the function used to calculate the distance between two given stops and a floor. There aren't many changes done, other than the line comparing the distance between the floor and stop b or a. Instead of two if statements, it has been replaced by one line.</p>

<h3><p>MM</p></h3>
<p>In this function the goal is to find the least walking cost just like before, but with the help of an 2D array storing all possible outcomes there. The reason is to check if the combination has already been calculated before so as to prevent the programme from re-calculating the same twice. Again, the function uses recursion to achieve it's end goal. The base case checking wether there are stops to be made. Afterwards, there's an if statement in order to ensure the combination has not already been done before. If not, then continue with a loop up until max floor. In the loop, the distance between the current floor and the next one is calculated using fw. Then, in another variable, the total distance is calculated and checked to decide if it's less or more than the previous min cost. The parameters for this function are overall similar with the one in recurse, with the addition of an another 2D array used tp store the stops made and the 2D array for the cost.</p>

<h2><p>DP</p></h2>
<p>NOTE: If uoa bot shows that dp passes no checks, it's a printing issues most likely. DP works properly.</p>
<p>Dynamic Programming is a method for designing algorithms. An algorithm designed with Dynamic Programming divides the problem into subproblems, finds solutions to the subproblems, and puts them together to form a complete solution to the problem we want to solve. Just as the rest, this method consist of the same helper functions mentioned above. (with a slight difference in name)</p>

<p>DP and memoization dont differ much from each other, other than one start from bottom up and the other the opposite. The M function is again a recursice function with a base case i == 1. The overall logic mirrors the function used in memoization with slight alterations tp fit the criteria needed. Apart, from that, this is also the default method used. Reason is, it's the fastest of them all.</p>

<h6><p>REFERENCES</p></h6>
<h6><p>https://www.w3schools.com/dsa/dsa_ref_dynamic_programming.php</p></h6>
<h6><p>https://en.wikipedia.org/</p></h6>
<h6><p>https://stackoverflow.com/</p></h6>
<h6><p>https://stackoverflow.com/</p></h6>
<p>Selection sort was taken from lectures' powerpoint.</p>

<h6><p>Rest in piece my beloved cat Lucy.</p></h6>
