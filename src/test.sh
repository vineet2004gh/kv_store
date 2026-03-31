for i in {1..1000}; do
    echo "SET key$i value$i" | nc localhost 8080 &
done