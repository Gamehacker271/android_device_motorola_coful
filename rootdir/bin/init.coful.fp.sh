#!/vendor/bin/sh
# Dual-sensor fingerprint selector (Chipone / FocalTech) for Moto G31 (coful)

PERSIST_ID=/mnt/vendor/persist/fps/vendor_id
PROP_SENSOR=vendor.hw.fingerprint.sensor
PROP_STATUS=vendor.hw.fingerprint.status

vendor=""
if [ -r "$PERSIST_ID" ]; then
    read -r vendor < "$PERSIST_ID" 2>/dev/null
fi

if [ "$vendor" = "focal" ]; then
    first="focal"
    second="chipone"
else
    first="chipone"
    second="focal"
fi

setprop "$PROP_STATUS" "none"
setprop "$PROP_SENSOR" "$first"

# Wait up to 4 seconds for the selected HAL to report status=ok
for i in 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20; do
    if [ "$(getprop "$PROP_STATUS")" = "ok" ]; then
        echo "$first" > "$PERSIST_ID" 2>/dev/null
        exit 0
    fi
    sleep 0.2
done

# Fallback to the other sensor variant if the first HAL did not initialize
setprop "$PROP_STATUS" "none"
setprop "$PROP_SENSOR" "$second"

for i in 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20; do
    if [ "$(getprop "$PROP_STATUS")" = "ok" ]; then
        echo "$second" > "$PERSIST_ID" 2>/dev/null
        exit 0
    fi
    sleep 0.2
done

exit 0
