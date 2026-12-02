
#include <Novice.h>
#include <cmath>
#include <cstdint>
#ifdef _DEBUG
#include <imgui.h>
#endif

#include <algorithm> // std::max, std::min 用
#include <chrono>

const char kWindowTitle[] = "LE2B_29_ヤマトユウヤ_タイトル";

struct Vector2 {
	float x;
	float y;
};

Vector2 Bezier(const Vector2& p0, const Vector2& p1, const Vector2& p2, float t) {

	Vector2 result{};
	result.x = ((1 - t) * (1 - t)) * p0.x + 2 * t * (1 - t) * p1.x + (t * t) * p2.x;
	result.y = ((1 - t) * (1 - t)) * p0.y + 2 * t * (1 - t) * p1.y + (t * t) * p2.y;
	return result;
}

Vector2 BezierDerivative(const Vector2& p0, const Vector2& p1, const Vector2& p2, float t) {
	Vector2 result;
	result.x = 2 * (p1.x - p0.x) + 2 * t * (p0.x - (2 * p1.x) + p2.x);
	result.y = 2 * (p1.y - p0.y) + 2 * t * (p0.y - (2 * p1.y) + p2.y);
	return result;
}

float Length(const Vector2& v) { return std::sqrt(v.x * v.x + v.y * v.y); }

Vector2 Normalize(const Vector2& v) {
	float lenght = Length(v);
	if (lenght == 0.0f)return {0.0f, 0.0f};
	return {v.x / lenght, v.y / lenght};
}

Vector2 p0{200, 570};
Vector2 p1{800, 70};
Vector2 p2{1080, 570};

static inline Vector2 operator*(float s, const Vector2& v) { return {s * v.x, s * v.y}; }
static inline Vector2 operator*(const Vector2& v, float s) { return {s * v.x, s * v.y}; }
static inline Vector2 operator+(const Vector2& v1, const Vector2& v2) { return {v1.x + v2.x, v1.y + v2.y}; }
static inline Vector2 operator-(const Vector2& v1, const Vector2& v2) { return {v1.x - v2.x, v1.y - v2.y}; }

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1280, 720);

	// キー入力結果を受け取る箱
	char keys[256] = {0};
	char preKeys[256] = {0};

	float speed = 350.0f;
	float deltaTime = 0;
	int kRoadSegments = 200;
	float t = 0.0f;
	float t2 = 0.0f;
	Vector2 prevPosition = Bezier(p0, p1, p2, t);
	Vector2 prevPosition2 = Bezier(p0, p1, p2, t2);
	Vector2 forward{2.0f, 2.0f};
	Vector2 forward2{2.0f, 2.0f};

	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0) {

		// フレームの開始
		Novice::BeginFrame();

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		///
		/// ↓更新処理ここから
		///

		deltaTime = 1.0f / 60.0f;

		Vector2 derivative = BezierDerivative(p0, p1, p2, t);
		Vector2 derivative2 = BezierDerivative(p0, p1, p2, t2);
		float h = speed * deltaTime / Length(derivative);
		t += h;

		t2 += deltaTime / 3.0f;
		if (t2 > 1.0f) {
			t2 = 0.0f;
		}
		if (t >= 1.0f) {
			t = 0.0f;
		}

		Vector2 position = Bezier(p0, p1, p2, t);
		Vector2 position2 = Bezier(p0, p1, p2, t2);
		float measuredSpeed = Length(position - prevPosition) / deltaTime;
		float measuredSpeed2 = Length(position2 - prevPosition2) / deltaTime;
		prevPosition = position;
		prevPosition2 = position2;

		ImGui::Begin("Bezier");
		ImGui::SliderFloat("speed", &speed, 100.0f, 800.0f);
		ImGui::Text("Car A t:%.2f", t);
		ImGui::Text("speed:%.2f px/s", measuredSpeed);
		ImGui::Text("Car B t:%.2f", t2);
		ImGui::Text("speed:%.2f px/s", measuredSpeed2);
		ImGui::End();

		forward = Normalize(derivative);
		forward2 = Normalize(derivative2);

		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///

		for (int i = 0; i < kRoadSegments; i++) {
			float t0 = static_cast<float>(i) / static_cast<float>(kRoadSegments);
			float t1 = static_cast<float>(i + 1) / static_cast<float>(kRoadSegments);
			Vector2 c0 = Bezier(p0, p1, p2, t0);
			Vector2 c1 = Bezier(p0, p1, p2, t1);
			Novice::DrawLine(static_cast<int>(c0.x), static_cast<int>(c0.y), static_cast<int>(c1.x), static_cast<int>(c1.y), 0xFFFFFFFF);
		}

		{ /*車１*/
			Vector2 side{-forward.y, forward.x};
			Vector2 tip = position + forward * 20.0f;
			Vector2 back = position - forward * 12.0f;
			Vector2 left = back - side * 12.0f;
			Vector2 right = back + side * 12.0f;

			Novice::DrawTriangle((int)tip.x, (int)tip.y, (int)right.x, (int)right.y, (int)left.x, (int)left.y, 0xFFA500FF, kFillModeSolid);
		}

		{ /*車2*/
			Vector2 side{-forward2.y, forward2.x};
			Vector2 tip = position2 + forward2 * 20.0f;
			Vector2 back = position2 - forward2 * 12.0f;
			Vector2 left = back - side * 12.0f;
			Vector2 right = back + side * 12.0f;

			Novice::DrawTriangle((int)tip.x, (int)tip.y, (int)right.x, (int)right.y, (int)left.x, (int)left.y, 0x9ACD32FF, kFillModeSolid);
		}

		///----------------
		/// ↑描画処理ここまで
		///----------------

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}
