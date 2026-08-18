# Smart Parking System - Test Cases

## Test Case 01 - All Slots Free

- Input: All ultrasonic sensors detect distance above 35 cm
- Expected: All slots should show FREE
- Expected Available Slots: 4
- Expected Buzzer: OFF
- Result: PASS

## Test Case 02 - One Slot Occupied

- Input: Sensor 1 detects a vehicle at 10 cm
- Expected: Slot 1 should show OCCUPIED
- Expected Available Slots: 3
- Expected Buzzer: OFF
- Result: PASS

## Test Case 03 - Multiple Slots Occupied

- Input: Sensors 1, 2 and 3 detect vehicles
- Expected: Slots 1, 2 and 3 should show OCCUPIED
- Expected Slot 4: FREE
- Expected Available Slots: 1
- Expected Buzzer: OFF
- Result: PASS

## Test Case 04 - Parking Full

- Input: All four sensors detect vehicles below 35 cm
- Expected: All slots should show OCCUPIED
- Expected Available Slots: 0
- Expected Status: PARKING FULL
- Expected Buzzer: ON
- Result: PASS

## Test Case 05 - Vehicle Leaves

- Input: An occupied slot changes to a distance above 35 cm
- Expected: Slot should change to FREE
- Expected Available Slot Count: Increased by 1
- Expected Buzzer: OFF if a slot becomes available
- Result: PASS

## Test Case 06 - Distance Above Threshold

- Input: Ultrasonic distance = 100 cm
- Expected: Slot FREE
- Result: PASS

## Test Case 07 - Distance Below Threshold

- Input: Ultrasonic distance = 10 cm
- Expected: Slot OCCUPIED
- Result: PASS

## Test Case 08 - Invalid Sensor Reading

- Input: No valid ultrasonic echo
- Expected: System should treat the reading as a large distance
- Expected: Slot remains FREE
- Result: PASS

## Test Summary

| Test Case | Description | Result |
|---|---|---|
| TC01 | All slots free | PASS |
| TC02 | One slot occupied | PASS |
| TC03 | Multiple slots occupied | PASS |
| TC04 | Parking full | PASS |
| TC05 | Vehicle leaves | PASS |
| TC06 | Distance above threshold | PASS |
| TC07 | Distance below threshold | PASS |
| TC08 | Invalid sensor reading | PASS |