#include "codeeditor.h"
#include <QPainter>
#include <QTextBlock>
#include <QDebug>

CodeEditor::CodeEditor(QWidget *parent) : QPlainTextEdit(parent)
{
    lineNumberArea = new LineNumberArea(this);
    lineNumberVisible = true;

    connect(this, &CodeEditor::blockCountChanged, this, &CodeEditor::updateLineNumberAreaWidth);
    connect(this, &CodeEditor::updateRequest, this, &CodeEditor::updateLineNumberArea);
    connect(this, &CodeEditor::cursorPositionChanged, this, &CodeEditor::highlightCurrentLine);

    updateLineNumberAreaWidth(0);
    highlightCurrentLine();
}

void CodeEditor::setLineNumberVisible(bool visible)
{
    if (lineNumberVisible == visible) {
        return;
    }

    lineNumberVisible = visible;
    qDebug() << "Line number visibility changed to:" << visible;

    if (lineNumberVisible) {

        int width = lineNumberAreaWidth();
        setViewportMargins(width, 0, 0, 0);
        lineNumberArea->show();

        QRect cr = contentsRect();
        lineNumberArea->setGeometry(QRect(cr.left(), cr.top(), width, cr.height()));

        qDebug() << "Showing line numbers, width:" << width;
        qDebug() << "Line number area geometry:" << lineNumberArea->geometry();
    } else {

        setViewportMargins(0, 0, 0, 0);
        lineNumberArea->hide();
        qDebug() << "Hiding line numbers";
    }

    viewport()->update();
    update();
}

int CodeEditor::lineNumberAreaWidth()
{
    if (!lineNumberVisible) {
        return 0;
    }

    int digits = 1;
    int max = qMax(1, blockCount());
    while (max >= 10) {
        max /= 10;
        ++digits;
    }

    int space = 3 + fontMetrics().horizontalAdvance(QLatin1Char('9')) * digits;
    return space;
}

void CodeEditor::updateLineNumberAreaWidth(int /* newBlockCount */)
{
    if (lineNumberVisible) {
        int width = lineNumberAreaWidth();
        setViewportMargins(width, 0, 0, 0);
        qDebug() << "Setting viewport margins to:" << width;
    } else {
        setViewportMargins(0, 0, 0, 0);
        qDebug() << "Setting viewport margins to: 0";
    }
}

void CodeEditor::updateLineNumberArea(const QRect &rect, int dy)
{
    if (!lineNumberVisible) {
        return;
    }

    if (dy) {
        lineNumberArea->scroll(0, dy);
    } else {
        lineNumberArea->update(0, rect.y(), lineNumberArea->width(), rect.height());
    }

    if (rect.contains(viewport()->rect())) {
        updateLineNumberAreaWidth(0);
    }
}

void CodeEditor::resizeEvent(QResizeEvent *e)
{
    QPlainTextEdit::resizeEvent(e);

    if (lineNumberVisible) {
        QRect cr = contentsRect();
        lineNumberArea->setGeometry(QRect(cr.left(), cr.top(), lineNumberAreaWidth(), cr.height()));
        qDebug() << "Resize event - Line number area geometry:" << lineNumberArea->geometry();
    }
}

void CodeEditor::highlightCurrentLine()
{
    QList<QTextEdit::ExtraSelection> extraSelections;

    if (!isReadOnly()) {
        QTextEdit::ExtraSelection selection;

        QColor lineColor = QColor(Qt::yellow).lighter(160);

        selection.format.setBackground(lineColor);
        selection.format.setProperty(QTextFormat::FullWidthSelection, true);
        selection.cursor = textCursor();
        selection.cursor.clearSelection();
        extraSelections.append(selection);
    }

    setExtraSelections(extraSelections);
}

void CodeEditor::lineNumberAreaPaintEvent(QPaintEvent *event)
{
    if (!lineNumberVisible) {
        return;
    }

    QPainter painter(lineNumberArea);
    painter.fillRect(event->rect(), Qt::lightGray);

    QTextBlock block = firstVisibleBlock();
    int blockNumber = block.blockNumber();
    int top = qRound(blockBoundingGeometry(block).translated(contentOffset()).top());
    int bottom = top + qRound(blockBoundingRect(block).height());

    while (block.isValid() && top <= event->rect().bottom()) {
        if (block.isVisible() && bottom >= event->rect().top()) {
            QString number = QString::number(blockNumber + 1);
            painter.setPen(Qt::black);
            painter.drawText(0, top, lineNumberArea->width(), fontMetrics().height(),
                             Qt::AlignRight, number);
        }

        block = block.next();
        top = bottom;
        bottom = top + qRound(blockBoundingRect(block).height());
        ++blockNumber;
    }
}
