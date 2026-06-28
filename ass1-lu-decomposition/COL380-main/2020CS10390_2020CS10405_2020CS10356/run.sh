if [ $1 == "G" ] 
then
   ./gen $2 

elif [ $1 == "O" ] 
then
    ./openmp_lud $2 $3 $4

elif [ $1 == "P" ] 
then
    ./pthread_lud $2 $3 $4

elif [ $1 == "S" ] 
then
    ./seq_lud $2 $3

elif [ $1 == "V" ] 
then
    ./verify $2 $3 $4 $5 $6

else
 echo "Argument not found"
 
fi