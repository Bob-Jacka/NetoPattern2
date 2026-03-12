#include <algorithm>
#include <iostream>
#include <string>

class Text {
    public:
        virtual ~Text() = default;

        Text() = default;

        virtual void render(const std::string &data) const {
            std::cout << data;
        }
};


class DecoratedText : public Text {
    public:
        explicit DecoratedText(Text *text) : text_(text) {
        }

        ~DecoratedText() override {
            delete text_;
        }

        Text *text_;
};

class ItalicText final : public DecoratedText {
    public:
        explicit ItalicText(Text *text) : DecoratedText(text) {
        }

        void render(const std::string &data) const override {
            std::cout << "<i>";
            text_->render(data);
            std::cout << "</i>";
        }
};

class BoldText final : public DecoratedText {
    public:
        explicit BoldText(Text *text) : DecoratedText(text) {
        }

        void render(const std::string &data) const override {
            std::cout << "<b>";
            text_->render(data);
            std::cout << "</b>";
        }
};

class Link final : public DecoratedText {
    public:
        explicit Link(Text *text) : DecoratedText(text) {
        }

        void render(const std::string &data1, const std::string &data2) const {
            std::cout << "<a href=";
            text_->render(data1);
            std::cout << ">";
            text_->render(data2);
            std::cout << "</a>";
        }
};

class Reversed final : public DecoratedText {
    public:
        explicit Reversed(Text *text) : DecoratedText(text) {
        }

        void render(const std::string &data) const override {
            std::string reversed_data = data; //non const copy
            std::ranges::reverse(reversed_data);
            text_->render(reversed_data);
        }
};

class Paragraph final : public DecoratedText {
    public:
        explicit Paragraph(Text *text) : DecoratedText(text) {
        }

        void render(const std::string &data) const override {
            std::cout << "<p>";
            text_->render(data);
            std::cout << "</p>";
        }
};

void new_line() {
    std::cout << "\n";
}

int main() {
    const auto text_block1 = new ItalicText(new BoldText(new Text()));
    text_block1->render("Hello world");
    delete text_block1;
    new_line();

    const auto text_block2 = new Paragraph(new Text());
    text_block2->render("Hello world");
    delete text_block2;
    new_line();

    const auto text_block3 = new Reversed(new Text());
    text_block3->render("Hello world");
    delete text_block3;
    new_line();

    const auto text_block4 = new Link(new Text());
    text_block4->render("netology.ru", "Hello world");
    delete text_block4;
}
