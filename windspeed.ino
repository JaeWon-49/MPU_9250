#include <MPU9250.h>

MPU9250 mpu;
float angleY = 0;           // Y축 기울기 각도
float windSpeed = 0;        // 추정된 바람 속도
float calibrationAngle = 0; // 초기 보정 각도
bool isCalibrated = false;  // 초기 보정 완료 여부
float prevAngleY = 0;       // 이전 Y축 기울기 각도
float sensorweight = 0.05;

void setup() {
    Serial.begin(115200);
    Wire.begin();
    if (!mpu.setup(0x68)) {
        while (1) {
            Serial.println("MPU9250 연결 실패");
            delay(500);
        }
    }

    Serial.println("MPU9250 연결 성공");
    Serial.println("보정 중... 센서를 가만히 두세요.");
    delay(5000); // 초기 보정 시간 동안 센서를 고정 상태로 두기
    calibrationAngle = getTiltAngle();
    isCalibrated = true;
}

void loop() {
    if (mpu.update()) {
        if (isCalibrated) {
            angleY = getTiltAngle(); // 현재 Y축 기울기 각도 계산

            // Y축 기울기 각도가 이전 값보다 감소할 때만 기울기 각도와 바람 속도 계산
            if (angleY < prevAngleY) {
                // 기울기 각도 차이에 따라 바람 속도 추정
                float angleDifference = abs(angleY - calibrationAngle);

                // 기울기 각도 차이에 따라 바람 속도를 추정
                windSpeed = calculateWindSpeed(angleDifference);

                Serial.print("Wind Speed: ");
                Serial.println(windSpeed);
            }

            // 이전 Y축 기울기 각도 값을 현재 값으로 업데이트
            prevAngleY = angleY;
            
            delay(100); // 측정 주기 설정
        }
    }
}

// Y축 기울기 각도 계산 함수
float getTiltAngle() {
    float accelY = mpu.getAccY();
    float accelZ = mpu.getAccZ();
    return atan2(accelY, accelZ) * 180 / PI; // Y축 기울기 각도를 도(degree) 단위로 계산
}

// 기울기 차이에 따른 바람 속도 계산 함수
float calculateWindSpeed(float angleDifference) {
    // 주어진 공식을 사용하여 바람 속도를 계산
    float angleDifferenceRad = angleDifference * PI / 180; // 각도를 라디안으로 변환
    return sqrt((sensorweight * 9.8 * sin(angleDifferenceRad)) / 
                (0.6125 * (0.000784 * (sin(angleDifferenceRad) + cos(angleDifferenceRad)) + 0.0028 * cos(angleDifferenceRad)))); 
}
