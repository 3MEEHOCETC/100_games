class Paddle {
    public:
    Rectangle rect;
    Color color;

    Paddle(float x, float y, float w, float h, Color c) {
        rect = { x, y, w, h };
        color = c;
    }
    void Update() {
        rect.x = GetMouseX() - rect.width / 2.0f;
        //ограничение движения экраном
        if (rect.x < 0) rect.x = 0;
        if (rect.x > GetScreenWidth() - rect.width) rect.x = GetScreenWidth() - rect.width;

    }
    void Draw() {
        DrawRectangleRec(rect, color);
    }
}