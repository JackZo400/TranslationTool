#include "TranslationEngine.h"

TranslationEngine::TranslationEngine(QObject* parent)
    : QObject(parent)
    , sourceLang("en")
    , targetLang("zh")
    , currentDomain(Domain::General)
{
    loadTerminology();
}

TranslationEngine::~TranslationEngine()
{
    // 清理资源
}

void TranslationEngine::setApiKey(const QString& key)
{
    QMutexLocker locker(&translationMutex);
    apiKey = key;
}

void TranslationEngine::setDomain(Domain domain)
{
    QMutexLocker locker(&translationMutex);
    currentDomain = domain;
}

void TranslationEngine::setSourceLanguage(const QString& lang)
{
    QMutexLocker locker(&translationMutex);
    sourceLang = lang;
}

void TranslationEngine::setTargetLanguage(const QString& lang)
{
    QMutexLocker locker(&translationMutex);
    targetLang = lang;
}

void TranslationEngine::translateText(const QString& text)
{
    if (text.isEmpty()) {
        emit translationFinished("");
        return;
    }

    // 先处理整篇文本，避免在分块边界破坏术语、段落或重复添加模拟前缀。
    const QString translated = performMockTranslationSync(text);
    const bool longInput = text.size() > chunkSize;
    QTimer::singleShot(1000, this, [this, translated, longInput]() {
        emit translationProgress(100);
        if (longInput)
            emit batchTranslationFinished(splitText(translated));
        else
            emit translationFinished(translated);
    });
}

void TranslationEngine::translateBatch(const QStringList& texts)
{
    QStringList translatedTexts;
    int completed = 0;

    for (const QString& text : texts) {
        // 使用模拟翻译
        QString translated = performMockTranslationSync(text);
        translatedTexts << translated;
        completed++;

        int progress = (completed * 100) / texts.size();
        emit translationProgress(progress);
    }

    emit batchTranslationFinished(translatedTexts);
}

QString TranslationEngine::performMockTranslationSync(const QString& text)
{
    // 模拟翻译结果
    QString translatedText = text;

    // 简单的模拟翻译规则
    if (sourceLang == "en" && targetLang == "zh") {
        // 这里可以添加一些简单的英译中规则
        translatedText = "【翻译结果】" + text;
    }
    else if (sourceLang == "zh" && targetLang == "en") {
        translatedText = "【Translation】" + text;
    }
    else {
        translatedText = "【Translated】" + text;
    }

    // 应用术语替换
    translatedText = applyTerminology(translatedText);

    // 后处理
    translatedText = postProcessTranslation(translatedText);

    return translatedText;
}

QString TranslationEngine::parseTranslationResponse(const QByteArray& response)
{
    // 模拟解析响应
    return "Parsed: " + QString(response);
}

QStringList TranslationEngine::splitText(const QString& text)
{
    QStringList chunks;
    for (qsizetype start = 0; start < text.size();) {
        qsizetype length = qMin(chunkSize, text.size() - start);
        // UTF-16 的代理对不能拆到两块中。
        if (start + length < text.size() && text.at(start + length).isLowSurrogate())
            --length;
        chunks.append(text.mid(start, length));
        start += length;
    }
    return chunks;
}

void TranslationEngine::loadTerminology()
{
    // 加载专业术语词典
    medicalTerms = {
        {"myocardial infarction", "心肌梗死"},
        {"hypertension", "高血压"},
        {"antibiotics", "抗生素"},
        {"diagnosis", "诊断"},
        {"treatment", "治疗"}
    };

    legalTerms = {
        {"plaintiff", "原告"},
        {"defendant", "被告"},
        {"jurisdiction", "司法管辖权"},
        {"contract", "合同"},
        {"lawsuit", "诉讼"}
    };

    technicalTerms = {
        {"algorithm", "算法"},
        {"blockchain", "区块链"},
        {"machine learning", "机器学习"},
        {"artificial intelligence", "人工智能"},
        {"cloud computing", "云计算"}
    };
}

QString TranslationEngine::applyTerminology(const QString& text)
{
    QString result = text;
    QMap<QString, QString>* currentTerms = nullptr;

    switch (currentDomain) {
    case Domain::Medical:
        currentTerms = &medicalTerms;
        break;
    case Domain::Legal:
        currentTerms = &legalTerms;
        break;
    case Domain::Technical:
        currentTerms = &technicalTerms;
        break;
    default:
        return result;
    }

    if (currentTerms) {
        for (auto it = currentTerms->begin(); it != currentTerms->end(); ++it) {
            // 使用正则表达式进行不区分大小写的替换
            QRegularExpression regex("\\b" + QRegularExpression::escape(it.key()) + "\\b",
                QRegularExpression::CaseInsensitiveOption);
            result.replace(regex, it.value());
        }
    }

    return result;
}

QString TranslationEngine::postProcessTranslation(const QString& text)
{
    // 后处理：修复标点、空格等
    QString result = text;

    // 修复中文标点后的空格
    result.replace(QRegularExpression("([。，；：？！])[ \\t]+"), "\\1");

    // 在英文和汉字之间添加空格
    result.replace(QRegularExpression("([a-zA-Z])([\\x{4e00}-\\x{9fff}])"), "\\1 \\2");
    result.replace(QRegularExpression("([\\x{4e00}-\\x{9fff}])([a-zA-Z])"), "\\1 \\2");

    // 移除多余的空格
    result.replace(QRegularExpression("[ \\t]+"), " ");

    return result.trimmed();
}

QString TranslationEngine::buildRequestData(const QString& text)
{
    // 构建请求数据的模拟实现
    return "Request data for: " + text;
}