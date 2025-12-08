#ifndef LINENUMBERTEXTEDIT_H
#define LINENUMBERTEXTEDIT_H

#include <QPlainTextEdit>
#include <QPainter>
#include <QTextBlock>

class LineNumberArea;

class LineNumberTextEdit : public QPlainTextEdit
{
    Q_OBJECT

public:
    LineNumberTextEdit(QWidget *parent = nullptr);
    int lineNumberAreaWidth();
    void lineNumberAreaPaintEvent(QPaintEvent *event);

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    QWidget *lineNumberArea;
};

class LineNumberArea : public QWidget
{
public:
    LineNumberArea(LineNumberTextEdit *editor) : QWidget(editor), editor(editor) {}
    QSize sizeHint() const override { return QSize(editor->lineNumberAreaWidth(), 0); }
protected:
    void paintEvent(QPaintEvent *event) override { editor->lineNumberAreaPaintEvent(event); }
private:
    LineNumberTextEdit *editor;
};

#endif // LINENUMBERTEXTEDIT_H
