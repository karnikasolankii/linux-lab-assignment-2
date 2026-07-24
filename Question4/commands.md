# Question 4 - Commands Executed

## Command 1

```bash
touch monitor_errors.sh app.log error_report.log commands.md explanation.md output.txt
mkdir -p screenshots
```

## Command 2

```bash
chmod +x monitor_errors.sh
```

## Command 3

```bash
ls -l monitor_errors.sh
```

## Command 4

```bash
: > app.log
: > error_report.log
```

## Command 5

```bash
./monitor_errors.sh
```

## Command 6

```bash
echo "INFO Server started successfully" >> app.log
echo "WARNING Disk usage is high" >> app.log
echo "ERROR Database connection failed" >> app.log
echo "INFO Retrying database connection" >> app.log
echo "ERROR Authentication service unavailable" >> app.log
```

## Command 7

```bash
cat app.log
```

## Command 8

```bash
cat error_report.log
```

## Command 9

```bash
{
    echo "===== COMPLETE APPLICATION LOG ====="
    cat app.log
    echo
    echo "===== ERROR REPORT ====="
    cat error_report.log
} > output.txt
```

## Command 10

```bash
cat output.txt
```