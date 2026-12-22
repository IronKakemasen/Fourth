#pragma once

namespace StringProcessing
{
	///文字列の中の特定の文字の ”後ろ” の文字列を返す
    inline std::string SkipFetch(std::string const& srcString_, char const signalChar_)
    {
        auto pos = srcString_.find(signalChar_);

        ErrorMessageOutput::Assert::DetectError
        (
            pos != std::string::npos,
            srcString_ + "の中に" + signalChar_ + "という文字なくね？",
            "StringProcessing.h"
        );

        //シグナルの文字から隣の文字を返す
        return srcString_.substr(pos + 1);
    }

    ///文字列の中の特定の文字より "前" の文字列を返す
    inline std::string FetchBefore(std::string const& srcString_, char const signalChar_)
    {
        auto pos = srcString_.find(signalChar_);

        if (pos == std::string::npos) return {};

        //シグナルの文字より前の文字列を返す
        return srcString_.substr(0, pos);
    }

	///引数のファイル指定子かどうかをチェック
    inline bool CheckFileExtension(std::string const& path_, std::string const& extension_)
	{
        ErrorMessageOutput::Assert::DetectError
        (
            path_.size() > extension_.size(),
            path_ + "のファイル指定子に" + extension_ + "なくね？",
            "StringProcessing.h"
        );

        size_t const extensionStart = path_.size() - extension_.size();

		std::string extension = path_.substr(extensionStart);

		return extension == extension_;
	}

    ///ファイル指定子を消す
    static std::string RemoveFileExtension(std::string const& path_)
    {
        std::size_t const dotPos = path_.find_last_of('.');

        if (dotPos == std::string::npos)
        {
            return path_;
        }

        return path_.substr(0, dotPos);
    }

    ///指定した位置以降を削除する
    inline std::string CutFrom(std::string const& srcString_, size_t removeStartPos_)
    {
        return srcString_.substr(0, removeStartPos_);
    }

    ///指定した位置までを削除する
    inline std::string CutTillDst(std::string const& srcString_, size_t removeEndPos_)
    {
        return srcString_.substr(removeEndPos_);
    }

    ///けつからn番目の文字をカットする
    inline std::string CutFromEnd(std::string const& srcString_, size_t const removeStartPos_)
    {
        auto const stringEndPos = srcString_.size() - removeStartPos_;

        return srcString_.substr(0, stringEndPos);
    }

}

